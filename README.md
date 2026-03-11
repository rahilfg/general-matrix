
# 3×3 Matrix Operations in C

A small, portable C project that implements common 3×3 matrix operations:

- Addition, subtraction
- Matrix multiplication (3×3 × 3×3)
- Scalar multiplication
- Transpose
- Determinant, trace
- Inverse (if non-singular)
- Identity matrix, equality checks with tolerance

Includes a simple CLI for interactive use.

## Build

### With GCC/Clang
```bash
make CC=gcc           # or CC=clang
./bin/matrix3x3
```

### With Wind River Diab Compiler (dcc)
If `dcc` is on PATH:
```bash
make CC=dcc
./bin/matrix3x3
```
> Notes for Diab:
> - The Makefile adds basic options for C11-ish mode and warnings. Tune flags for your target.
> - If building for an embedded target, replace the link step and provide the proper runtime/startup.

### Windows (MinGW or MSYS2)
```bat
make CC=gcc
bin\\matrix3x3.exe
```

## Usage
Run the program and follow the on-screen menu. You can:
- Enter matrices manually
- Pick predefined demo matrices
- Perform operations and see results immediately

## Files
- `include/matrix3x3.h` – API for 3×3 matrices
- `src/matrix3x3.c` – implementation
- `src/main.c` – CLI demo
- `Makefile` – build script

## License
MIT – do whatever you like, but no warranty.
