![Cover](assets/cover.png)

# Multiplayer Untangle

A multiplayer real-time network puzzle. The playing field contains vertices
(points) connected by edges (threads). Players move vertices around the field
so that no two threads intersect.

## Overview

- [Client architecture](docs/src/client_architecture.md)
- [Server architecture](docs/src/server_architecture.md)

## Build

### Build for Windows

> The commands are run in PowerShell from the project root.

**Debug:**

```powershell
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake'
cmake --build build/debug --config Debug
ctest --test-dir build/debug -C Debug --output-on-failure
```

**Release:**

```powershell
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake'
cmake --build build/release --config Release
ctest --test-dir build/release -C Release --output-on-failure
```

**Remove build artifacts:**

```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
Remove-Item -Force CMakeUserPresets.json -ErrorAction SilentlyContinue
```

### Build for Linux

> The commands are run in bash from the project root.
> `conan profile detect --force` is run once before the first build.

**Debug:**

```bash
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug \
  -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```

**Release:**

```bash
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release \
  -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```

**Remove build artifacts:**

```bash
rm -rf build
rm -f CMakeUserPresets.json
```
