
# N×N Matrix Library (C) — File I/O, Tests, Bench, C++ Wrapper

This is an extended version of the N×N matrix project featuring:

- **Runtime-sized N×N matrices** (`double`, row‑major)
- **Operations**: add, sub, mul, scalar, transpose
- **Metrics**: trace, determinant (Gaussian elimination + partial pivot), inverse (Gauss–Jordan + pivot)
- **File I/O**: `-f <file>` to load A & B from a file
- **Unit tests**: tiny runner (no external deps)
- **Benchmarks**: configurable sizes and optimization toggles
- **C++ wrapper**: header-only with `constexpr` identity & determinant helpers

## Build matrix CLI

### GCC/Clang
```bash
make BUILD=speed CC=gcc        # or CC=clang; BUILD: speed|size|debug
./bin/matrixNxN
```

### Wind River Diab (dcc)
```bash
make CC=dcc BUILD=speed
./bin/matrixNxN
```

### Windows (MSYS2/MinGW)
```bat
make CC=gcc BUILD=speed
bin\matrixNxN.exe
```

## CLI usage
```bash
./bin/matrixNxN                # interactive
./bin/matrixNxN -f matrices.txt
```

**File format (`-f`):**
Plain text, whitespace-separated numbers:
```
N
< A (N*N values row-major) >
< B (N*N values row-major) >
```
Example (`N=3`):
```
3
1 2 3  0 1 4  5 6 0
-2 1 0  3 0 0  1 4 5
```

## Unit tests
```bash
make test           # builds tests/test_runner and runs it
```

## Benchmarks
```bash
# Default: N=128 REPEAT=4 BUILD=speed
make bench

# Customize
make bench BENCH_N=256 REPEAT=3 BUILD=speed        # prioritize speed (-O2)
make bench BENCH_N=128 REPEAT=3 BUILD=size         # prioritize size (-Os)
make bench BENCH_N=64  REPEAT=5 BUILD=debug        # debug (-O0 -g)
```

## C++ wrapper demo
```bash
make cpp_demo CXX=g++               # or clang++
./bin/cpp_demo
```

---

## Files
- `include/matrix.h`       – C API
- `include/matrix.hpp`     – C++ wrapper + `constexpr` helpers
- `src/matrix.c`           – core ops
- `src/main.c`             – CLI with `-f` file loading
- `src/matrix_io.c`        – simple file loader
- `tests/test_main.c`      – tiny test runner
- `bench/bench.c`          – benchmark tool
- `examples/cpp_demo.cpp`  – C++ interop & `constexpr` demo
- `Makefile`               – build script (gcc/clang/diab), size/speed toggles

## License
MIT
