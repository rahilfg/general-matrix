
#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

// Very simple loader: expects whitespace-separated numbers
// Format:
// N
// A (N*N values, row-major)
// B (N*N values, row-major)
int mat_load_file(const char *path, Matrix *A_out, Matrix *B_out) {
    FILE *f = fopen(path, "r");
    if (!f) { perror("fopen"); return 0; }

    int n;
    if (fscanf(f, "%d", &n) != 1 || n <= 0) { fclose(f); return 0; }

    Matrix A = mat_zero(n);
    Matrix B = mat_zero(n);

    // Read A
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (fscanf(f, "%lf", &MAT_AT(A, i, j)) != 1) { mat_free(&A); mat_free(&B); fclose(f); return 0; }
        }
    }
    // Read B
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (fscanf(f, "%lf", &MAT_AT(B, i, j)) != 1) { mat_free(&A); mat_free(&B); fclose(f); return 0; }
        }
    }

    fclose(f);
    *A_out = A;
    *B_out = B;
    return 1;
}
