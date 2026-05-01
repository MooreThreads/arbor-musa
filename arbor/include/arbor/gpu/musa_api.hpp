#include <utility>
#include <string>

#include <musa.h>
#include <musa_runtime.h>
#include <musa_runtime_api.h>

#include <arbor/export.hpp>

namespace arb {
namespace gpu {

using DeviceProp = musaDeviceProp;

struct ARB_SYMBOL_VISIBLE api_error_type {
    musaError_t value;
    api_error_type(musaError_t e): value(e) {}

    operator bool() const {
        return value==musaSuccess;
    }

    bool is_invalid_device() const {
        return value == musaErrorInvalidDevice;
    }

    std::string name() const {
        std::string s = musaGetErrorName(value);
        return s;
    }

    std::string description() const {
        std::string s = musaGetErrorString(value);
        return s;
    }
};

inline api_error_type get_last_error() {
    return musaGetLastError();
}

inline api_error_type device_synchronize() {
    return musaDeviceSynchronize();
}

constexpr auto gpuMemcpyDeviceToHost = musaMemcpyDeviceToHost;
constexpr auto gpuMemcpyHostToDevice = musaMemcpyHostToDevice;
constexpr auto gpuMemcpyDeviceToDevice = musaMemcpyDeviceToDevice;
constexpr auto gpuHostRegisterPortable = musaHostRegisterPortable;

template <typename... ARGS>
inline api_error_type get_device_properties(ARGS &&... args) {
    return musaGetDeviceProperties(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type set_device(ARGS &&... args) {
    return musaSetDevice(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type device_memcpy(ARGS &&... args) {
    return musaMemcpy(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type device_memcpy_async(ARGS &&... args) {
    return musaMemcpyAsync(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type host_register(ARGS &&... args) {
    return musaHostRegister(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type host_unregister(ARGS &&... args) {
    return musaHostUnregister(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type device_malloc(ARGS &&... args) {
    return musaMalloc(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type device_free(ARGS &&... args) {
    return musaFree(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type device_mem_get_info(ARGS &&... args) {
    return musaMemGetInfo(std::forward<ARGS>(args)...);
}

#ifdef __MUSACC__

__device__
inline double gpu_atomic_add(double* address, double val) {
    return atomicAdd(address, val);
}

__device__
inline double gpu_atomic_sub(double* address, double val) {
    return gpu_atomic_add(address, -val);
}

__device__
inline float gpu_atomic_add(float* address, float val) {
    return atomicAdd(address, val);
}

__device__
inline float gpu_atomic_sub(float* address, float val) {
    return atomicAdd(address, -val);
}

__device__ __inline__ unsigned ballot(unsigned mask, unsigned is_root) {
    return __ballot_sync(mask, is_root);
}

__device__ __inline__ unsigned active_mask() {
    return __activemask();
}

__device__ __inline__ unsigned any(unsigned mask, unsigned width) {
    return __any_sync(mask, width);
}

template<typename T>
__device__ __inline__ T shfl_up(unsigned mask, T var, unsigned lane_id, unsigned shift) {
    return __shfl_up_sync(mask, var, shift);
}

template<typename T>
__device__ __inline__ T shfl_down(unsigned mask, T var, unsigned lane_id, unsigned shift) {
    return __shfl_down_sync(mask, var, shift);
}
#endif

} // namespace gpu
} // namespace arb
