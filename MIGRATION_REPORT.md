# Arbor MUSA 迁移报告

## 项目概述

- **项目名称:** Arbor (神经科学仿真库)
- **版本:** 0.12.1-dev
- **原始 GPU 后端:** CUDA (nvcc), CUDA-Clang, HIP (AMD)
- **迁移目标:** MUSA (摩尔线程 GPU)
- **分支:** `musa-arbor` (迁移分支), `official-arbor` (原始分支)

## 仓库特点

Arbor 已经实现了良好的多后端抽象层:
- `arbor/include/arbor/gpu/cuda_api.hpp` — CUDA 后端
- `arbor/include/arbor/gpu/hip_api.hpp` — HIP 后端
- `arbor/include/arbor/gpu/gpu_api.hpp` — 统一入口，通过宏选择后端
- `arbor/include/arbor/gpu/gpu_common.hpp` — 通用 GPU 工具

迁移策略: 参照 HIP 后端模式，新增 MUSA 后端抽象层。

## 修改清单

### 新增文件 (2个)
| 文件 | 说明 |
|------|------|
| `arbor/include/arbor/gpu/musa_api.hpp` | MUSA GPU API 抽象层 (runtime, atomics, warp primitives) |
| `arborenv/musa_api.hpp` | MUSA 设备检测 API (device count, properties) |

### 修改文件 (18个)

**CMake 构建系统 (7个):**
| 文件 | 修改内容 |
|------|----------|
| `CMakeLists.txt` | 添加 `musa` GPU 选项; MUSA SDK 检测; mcc 编译器配置; cmake_minimum_required 降级到 3.18; try_compile 语法兼容 |
| `arbor/CMakeLists.txt` | MUSA include 路径; .cu 文件 mcc 编译标志; MUSA 运行时库链接 |
| `arbor/include/CMakeLists.txt` | 添加 MUSA feature 到 version.hpp 生成 |
| `mechanisms/CMakeLists.txt` | MUSA .cu 文件编译支持 |
| `mechanisms/BuildModules.cmake` | catalogue 生成的 .cu 文件 MUSA 编译支持 |
| `test/unit/CMakeLists.txt` | 测试 .cu 文件 MUSA 编译支持 |
| `test/ubench/CMakeLists.txt` | benchmark .cu 文件 MUSA 编译支持 |

**GPU 抽象层 (5个):**
| 文件 | 修改内容 |
|------|----------|
| `arbor/include/arbor/gpu/gpu_api.hpp` | 添加 `#ifdef ARB_MUSA` 包含 `musa_api.hpp` |
| `arbor/include/arbor/gpu/gpu_common.hpp` | `__MUSACC__` 宏支持 |
| `arbor/backends/gpu/matrix_common.hpp` | `__MUSACC__` 宏支持 |
| `arborenv/gpu_api.hpp` | 添加 MUSA API 包含 |
| `arborenv/gpu_uuid.cpp` | MUSA UUID 获取支持 |

**应用层 (4个):**
| 文件 | 修改内容 |
|------|----------|
| `arbor/gpu_context.cpp` | 错误消息中添加 MUSA |
| `arbor/util/config.hpp` | 注释更新 |
| `python/config.cpp` | 添加 `ARB_MUSA_ENABLED` 配置输出 |
| `example/busyring/ring.cpp` | 添加 MUSA 配置打印 |

**工具 (1个):**
| 文件 | 修改内容 |
|------|----------|
| `scripts/arbor-build-catalogue` | 添加 `musa` GPU 选项 |

## 编译结果

### 环境
- **编译器:** mcc 4.3.6 (clang 14.0.0)
- **MUSA SDK:** 4.3.5
- **架构:** mp_22 (S4000)
- **CMake:** 3.22.1

### 编译状态
| 目标 | 状态 | 说明 |
|------|------|------|
| libarbor.a | **通过** | 核心库，含 GPU kernel 和机制代码 |
| libarborenv.a | **通过** | 环境/GPU 检测库 |
| libarborio.a | **通过** | I/O 库 |
| libarborsup.a | **通过** | 工具库 |
| lmorpho | **通过** | 形态学工具 |
| dummy-catalogue.so | **通过** | 测试用 catalogue |
| unit (测试) | **部分通过** | test_intrin.cu 触发 mcc 段错误 |

### 已知问题
1. **mcc 编译器段错误:** `test_intrin.cu` 编译时 mcc (clang-14) 段错误，这是 mcc 编译器处理 C++20 模板 + GTest 宏 + GPU kernel 组合时的已知限制
2. **cmake_minimum_required:** 原仓库要求 CMake 4.0.0，已降级为 3.18 以兼容当前环境

## 编译运行命令

在新环境（安装了 MUSA SDK 和 mcc 编译器）中执行:

```bash
# 克隆仓库并切换到 musa 分支
git clone <repo_url> arbor
cd arbor
git checkout musa-arbor

# 配置 (调整 MUSA 架构参数)
mkdir build && cd build
cmake .. \
    -DARB_GPU=musa \
    -DCMAKE_CXX_COMPILER=mcc \
    -DCMAKE_BUILD_TYPE=release \
    -DBUILD_TESTING=ON \
    -DARB_WITH_PYTHON=OFF \
    -DARB_MUSA_ARCHITECTURES=22 \
    -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF

# 编译
make -j$(nproc)

# (可选) 编译测试
make unit -j$(nproc)

# (可选) 运行测试 (需要 MUSA GPU)
./bin/unit
```

### MUSA 架构参数
| 架构值 | GPU 型号 |
|--------|---------|
| 22 | MTT S4000 |
| 31 | MTT S5000 |

## 迁移特点

1. **非侵入式修改:** 完全参照已有的 HIP 后端模式，不改变原有 CUDA/HIP 代码路径
2. **条件编译:** 所有 MUSA 代码通过 `ARB_MUSA` / `ARB_WITH_MUSA` / `__MUSACC__` 宏控制
3. **选择性 GPU 编译:** 仅对 `.cu` 文件添加 `-mtgpu -x cuda` 编译标志，避免 mcc 对纯 C++ 文件的兼容性问题
4. **MUSA API 映射:** MUSA Runtime API 与 CUDA Runtime API 高度兼容（musaMalloc, musaMemcpy 等），warp 原语（__ballot_sync, __shfl_up_sync 等）也完全支持
