# AEGIS

**Autonomous Exploration, Guidance & Intelligent Simulation**: a small
robotics simulator written in C++20, built step by step.

## Build and test

Needs CMake 3.20+ and a C++20 compiler (MSVC, MinGW g++ or Linux g++/clang).

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With the Visual Studio generator, add `-C Debug` to the `ctest` line.
