# arbor-musa MIGRATION REPORT

This document summarizes the public MUSA adaptation for arbor-musa.

## Scope

arbor-musa inherits Arbor v0.13.0-dev from https://github.com/arbor-sim/arbor at baseline commit `b05c3ec2802cd11d71c1a216e28b65cc4ae4f0ad`. Moore Threads maintains the MUSA adaptation on `origin/musa-arbor` at commit `423179996285a767732c427fc69c2af94990d5f5`.

## MUSA Integration

- adds musa as an ARB_GPU backend option in the CMake configuration
- adds MUSA compiler, runtime, and generated mechanism handling for GPU builds
- retains inherited CUDA, HIP, CPU, Python, documentation, examples, and tests

## Build Integration

```bash
cmake -S . -B build -DARB_GPU=musa -DCMAKE_CXX_COMPILER=/usr/local/musa/bin/mcc
cmake --build build
```

The commands above identify the source build entry points for MUSA-enabled builds. They are provided for users of this repository and are not a record of validation performed during publication.

## Source Completeness

The upstream source layout is retained, including non-MUSA platform code, examples, tests, documentation, and third-party notices. Retaining that material preserves source completeness and upstream attribution.
