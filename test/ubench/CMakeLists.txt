include(ExternalProject)

# List of micro benchmarks to build.

set(bench_sources
    accumulate_functor_values.cpp
    default_construct.cpp
    event_setup.cpp
    event_binning.cpp
    fvm_discretize.cpp
    mech_vec.cpp
    task_system.cpp
    merge.cpp
)

if(ARB_WITH_GPU)
list(APPEND bench_sources
    cuda_compare_and_reduce.cu
    cuda_reduce_by_key.cu
)
if(ARB_WITH_CUDA_CLANG OR ARB_WITH_HIP_CLANG)
    set_source_files_properties(cuda_compare_and_reduce.cu cuda_reduce_by_key.cu PROPERTIES LANGUAGE CXX)
elseif(ARB_WITH_MUSA)
    set_source_files_properties(cuda_compare_and_reduce.cu cuda_reduce_by_key.cu
        PROPERTIES LANGUAGE CXX COMPILE_OPTIONS "-mtgpu;-x;cuda;${MUSA_ARCH_FLAGS}")
endif()
endif()

# Build benches.

foreach(bench_src ${bench_sources})
    string(REGEX REPLACE "\\.[^.]*$" "" bench_exe ${bench_src})
    add_executable(${bench_exe} EXCLUDE_FROM_ALL "${bench_src}")

    target_link_libraries(${bench_exe} arbor arborio arbor-private-headers ext-bench)
    target_include_directories(${bench_exe} PRIVATE $<BUILD_INTERFACE:${unordered_dense_SOURCE_DIR}/include>)
    target_compile_options(${bench_exe} PRIVATE ${ARB_CXX_FLAGS_TARGET_FULL})
    target_compile_definitions(${bench_exe} PRIVATE "-DDATADIR=\"${CMAKE_CURRENT_SOURCE_DIR}/../swc\"")
    list(APPEND bench_exe_list ${bench_exe})
endforeach()

add_custom_target(ubenches DEPENDS ${bench_exe_list})
