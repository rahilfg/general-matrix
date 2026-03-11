
# N×N Matrix Operations in C

A portable C project that implements common **N×N** matrix operations with dynamic size at runtime:

- Addition, subtraction
- Matrix multiplication (N×N × N×N)
- Scalar multiplication
- Transpose
- Trace, determinant (partial-pivot LU/Gaussian elimination)
- Inverse (Gauss–Jordan with partial pivoting)
- Identity matrix, equality checks with tolerance

Includes an interactive CLI.

## Build

### GCC/Clang
```bash
make CC=gcc        # or CC=clang
./bin/matrixNxN
```

### Wind River Diab (dcc)
```bash
make CC=dcc
./bin/matrixNxN
```

### Windows (MSYS2/MinGW)
```bat
make CC=gcc
bin\\matrixNxN.exe
```

## Usage
Run the program and follow the prompts:
1. Enter `N` (size) for square matrices.
2. Enter values for A and B in row-major order or type `d` to use demo matrices.
3. Choose operations from the menu.

## Files
- `include/matrix.h` – public API for N×N matrices
- `src/matrix.c` – implementation
- `src/main.c` – CLI demo
- `Makefile` – build script with gcc/clang/diab

## Notes
- Uses `double` for numeric operations.
- Determinant and inverse use numerically stable elimination with partial pivoting. For very ill-conditioned matrices, results depend on floating-point precision.
- For embedded/size-constrained builds, consider reducing I/O or stripping features.

## License
MIT
