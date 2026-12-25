# bof3-sdk

Shared C++23 SDK facade and ABI contract headers for the BOF3 workspace, layered over `core`.

## Build, test and install

Install `core` first, then:

```sh
cmake -S . -B build -G Ninja -DBUILD_TESTING=ON \
  -DCMAKE_PREFIX_PATH="$PWD/../prefix" -DCMAKE_INSTALL_PREFIX="$PWD/prefix"
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```

Consume the installed package with CMake:

```cmake
find_package(Sdk CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE sdk::sdk)
```

Set `CMAKE_PREFIX_PATH` to the install prefix.

## Provenance

This project and the underlying [bof3-decomp](https://github.com/raulcorreia7/bof3-decomp)
decompilation started over from a clean slate and contain no code from `loopyd`. Earlier work by
`loopyd` prior to that restart was limited in scope, consisting mainly of an EMI extractor
(`emi-ex`) alongside early code that required continuous cleanup and removal rather than being
carried forward.

Separately, [loopyd/bof3-decompilation](https://github.com/loopyd/bof3-decompilation) is an
unauthorized external project published from a snapshot of private `rebof3-simple` work (its
earliest 324 commits from April to July 2026 are authored by `raulcorreia7`) without permission. A
pull request to remove that private infrastructure
([loopyd/bof3-decompilation#2](https://github.com/loopyd/bof3-decompilation/pull/2)) was closed
without being merged. That repository is unaffiliated with this project.
