# arbor-musa

arbor-musa is maintained by Moore Threads as a MUSA adaptation of Arbor, a multicompartment neural network simulation library with C++, Python, and GPU backend support.

## Source Lineage

- Upstream repository: https://github.com/arbor-sim/arbor
- Inherited source version: v0.13.0-dev
- Upstream baseline commit: `b05c3ec2802cd11d71c1a216e28b65cc4ae4f0ad`
- MUSA migration ref: `origin/musa-arbor`
- MUSA migration commit: `423179996285a767732c427fc69c2af94990d5f5`

## MUSA Adaptation

- adds musa as an ARB_GPU backend option in the CMake configuration
- adds MUSA compiler, runtime, and generated mechanism handling for GPU builds
- retains inherited CUDA, HIP, CPU, Python, documentation, examples, and tests

The repository preserves the inherited upstream source structure unless a file is part of the MUSA adaptation. CUDA, CPU, Python, examples, tests, documentation, and third-party source material are retained so the published tree remains a complete source distribution.

## Dependencies

- CMake
- C++ compiler
- Python tooling when building Python bindings
- MUSA SDK with mcc

Install project-specific dependencies according to the inherited build files and use a MUSA SDK environment when building MUSA targets.

## Build

```bash
cmake -S . -B build -DARB_GPU=musa -DCMAKE_CXX_COMPILER=/usr/local/musa/bin/mcc
cmake --build build
```

These commands describe the static source build entry points. This publication workflow did not run a build or runtime test.

## Basic Usage

- link Arbor libraries as in upstream Arbor
- configure with ARB_GPU=musa for Moore Threads GPU builds

## Repository Layout

- arbor, arborio, modcc: inherited library source
- cmake: backend selection and compiler integration
- python: optional Python package source

## Contributing

Contributions should keep MUSA-specific changes clearly scoped, preserve upstream attribution, and avoid removing inherited platform support unless a change is explicitly agreed for this fork.

## Attribution and License

This project is derived from Arbor at the source version and baseline listed above. Upstream copyright and notice material is retained in the source tree. See [LICENSE](LICENSE) for the Moore Threads license declaration for this MUSA adaptation and the inherited source license terms.
