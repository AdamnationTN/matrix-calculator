# Matrix Calculator

Desktop C++ app for 2x2 and 3x3 matrix and 2D/3D vector math, built as a learning project.



## Features
- Matrices (2x2, 3x3 and 4x4): add, subtract, scalar/matrix product, determinant, transpose, inverse, adjoint.
- Vectors (2D and 3D): core vector math operations.

## Build
```bash
git clone --recursive https://github.com/AdamnationTN/matrix-calculator.git
cd matrix-calculator
cmake -B build -G Ninja
cmake --build build  
```
If you already cloned without submodules, run `git submodule update --init --recursive`.Compile `main.cpp` with ```-std=c++20``` flag (since some of the functions included from C++20 standard required to be compiled in C++20 standard or the latest Standard), together with the `imgui` backend files and link GLFW and OpenGL.

## Layout & Credits
- `main.cpp` runs the app loop; `Matrix.h` and `Vector.h` hold the math types.
- UI powered by [Dear ImGui](https://github.com/ocornut/imgui) (MIT) and [GLFW](https://glfw.org) (zlib/libpng).
