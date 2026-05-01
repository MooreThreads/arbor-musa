#include <utility>
#include <string>

#include <musa.h>
#include <musa_runtime.h>
#include <musa_runtime_api.h>
#include <arborenv/export.hpp>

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

    bool no_device_found() const {
        return value == musaErrorNoDevice;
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

template <typename... ARGS>
inline api_error_type get_device_count(ARGS&&... args) {
    return musaGetDeviceCount(std::forward<ARGS>(args)...);
}

template <typename... ARGS>
inline api_error_type get_device_properties(ARGS&&... args) {
    return musaGetDeviceProperties(std::forward<ARGS>(args)...);
}
