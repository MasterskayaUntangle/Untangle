## Сборка для Windows

> Команды выполняются в PowerShell из корня проекта.

### Debug
```powershell
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake'
cmake --build build/debug --config Debug
ctest --test-dir build/debug -C Debug --output-on-failure
```

### Release
```powershell
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake'
cmake --build build/release --config Release
ctest --test-dir build/release -C Release --output-on-failure
```

### Удаление сборки
```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
```


## Сборка для Linux
> Команды выполняются в bash из корня проекта.
> conan profile detect --force — при первом запуске Conan.

### Debug
```bash
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug \
  -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```

### Release
```bash
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release \
  -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```
### Удаление сборки
```bash
rm -rf build
```
