# КДЗ-3: dlog
Header-only логгер с отложенной записью на C++ 17

## Требования
- CMake 3.10 и новее
- Компилятор с поддержкой С++17

## Сборка
Debug
```
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug && cmake --build build-debug -j
```
Release
```
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release && cmake --build build-release -j
```

## Запуск

Linux и MacOS:
```
./build-debug/demo
```

```
./build-release/demo
```

Windows:

```
.\build-debug\demo.exe
```

```
.\build-release\demo.exe
```


