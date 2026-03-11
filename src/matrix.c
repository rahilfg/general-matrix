
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "matrix.h"

#ifndef MAT_EPS_DEFAULT
#define MAT_EPS_DEFAULT 1e-9
#endif

static void *xmalloc(size_t sz) {
    void *p = malloc(sz);
    if (!p) { fprintf(stderr, "Out of memory\n"); exit(1); }
    return p;
}

Matrix mat_create(int n) {
    Matrix A; A.n = n; A.m = (double*)xmalloc((size_t)n*(size_t)n*sizeof(double));
    return A;
}

Matrix mat_zero(int n) {
    Matrix A = mat_create(n);
    memset(A.m, 0, (size_t)n*(size_t)n*sizeof(double));
    return A;
}

Matrix mat_identity(int n) {
    Matrix A = mat_zero(n);
    for (int i = 0; i < n; ++i) MAT_AT(A, i, i) = 1.0;
    return A;
}

Matrix mat_clone(const Matrix *A) {
    Matrix B = mat_create(A->n);
    memcpy(B.m, A->m, (size_t)A->n * (size_t)A->n * sizeof(double));
    return B;
}

void mat_free(Matrix *A) {
    if (A && A->m) { free(A->m); A->m = NULL; A->n = 0; }
}

int mat_equal_eps(const Matrix *A, const Matrix *B, double eps) {
    if (A->n != B->n) return 0;
    int n = A->n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (fabs(A->m[(size_t)i*n + j] - B->m[(size_t)i*n + j]) > eps)
                return 0;
    return 1;
}

int mat_is_identity_eps(const Matrix *A, double eps) {
    int n = A->n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            double target = (i == j) ? 1.0 : 0.0;
            if (fabs(MAT_AT((*A), i, j) - target) > eps) return 0;
        }
    return 1;
}

Matrix mat_add(const Matrix *A, const Matrix *B) {
    int n = A->n;
    Matrix C = mat_create(n);
    for (int i = 0; i < n*n; ++i) C.m[i] = A->m[i] + B->m[i];
    return C;
}

Matrix mat_sub(const Matrix *A, const Matrix *B) {
    int n = A->n;
    Matrix C = mat_create(n);
    for (int i = 0; i < n*n; ++i) C.m[i] = A->m[i] - B->m[i];
    return C;
}

Matrix mat_scalar(const Matrix *A, double k) {
    int n = A->n;
    Matrix C = mat_create(n);
    for (int i = 0; i < n*n; ++i) C.m[i] = A->m[i] * k;
    return C;
}

Matrix mat_mul(const Matrix *A, const Matrix *B) {
    int n = A->n;
    Matrix C = mat_zero(n);
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double aik = MAT_AT((*A), i, k);
            if (aik == 0.0) continue;
            for (int j = 0; j < n; ++j) {
                MAT_AT(C, i, j) += aik * MAT_AT((*B), k, j);
            }
        }
    }
    return C;
}

Matrix mat_transpose(const Matrix *A) {
    int n = A->n;
    Matrix T = mat_create(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            MAT_AT(T, i, j) = MAT_AT((*A), j, i);
    return T;
}

double mat_trace(const Matrix *A) {
    int n = A->n; double t = 0.0;
    for (int i = 0; i < n; ++i) t += MAT_AT((*A), i, i);
    return t;
}

// LU-like elimination to compute determinant with partial pivoting (no explicit L,U returned)
double mat_det(const Matrix *A) {
    int n = A->n;
    Matrix U = mat_clone(A);
    double det = 1.0;
    int sign = 1;

    for (int k = 0; k < n; ++k) {
        // pivot
        int p = k;
        double maxv = fabs(MAT_AT(U, k, k));
        for (int i = k+1; i < n; ++i) {
            double v = fabs(MAT_AT(U, i, k));
            if (v > maxv) { maxv = v; p = i; }
        }
        if (maxv < MAT_EPS_DEFAULT) { det = 0.0; goto done; }
        if (p != k) {
            // swap rows p <-> k
            for (int j = 0; j < n; ++j) {
                double tmp = MAT_AT(U, k, j);
                MAT_AT(U, k, j) = MAT_AT(U, p, j);
                MAT_AT(U, p, j) = tmp;
            }
            sign = -sign;
        }
        double pivot = MAT_AT(U, k, k);
        det *= pivot;
        // eliminate
        for (int i = k+1; i < n; ++i) {
            double f = MAT_AT(U, i, k) / pivot;
            MAT_AT(U, i, k) = 0.0;
            for (int j = k+1; j < n; ++j) {
                MAT_AT(U, i, j) -= f * MAT_AT(U, k, j);
            }
        }
    }
    det *= sign;

done:
    mat_free(&U);
    return det;
}

int mat_inverse(const Matrix *A, Matrix *inv_out, double *det_out) {
    int n = A->n;
    // Build augmented matrix [A | I]
    Matrix aug = mat_zero(n); // We'll not use this; create a raw buffer instead

    // We'll store augmented matrix in a flat array of size n x (2n)
    size_t cols = (size_t)2*n;
    double *M = (double*)malloc((size_t)n*cols*sizeof(double));
    if (!M) { fprintf(stderr, "Out of memory\n"); exit(1); }

    // Initialize [A | I]
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) M[(size_t)i*cols + j] = MAT_AT((*A), i, j);
        for (int j = 0; j < n; ++j) M[(size_t)i*cols + (n + j)] = (i == j) ? 1.0 : 0.0;
    }

    double det = 1.0; int sign = 1;

    // Gauss-Jordan with partial pivoting
    for (int k = 0; k < n; ++k) {
        // pivot search
        int p = k; double maxv = fabs(M[(size_t)k*cols + k]);
        for (int i = k+1; i < n; ++i) {
            double v = fabs(M[(size_t)i*cols + k]);
            if (v > maxv) { maxv = v; p = i; }
        }
        if (maxv < MAT_EPS_DEFAULT) {
            free(M);
            mat_free(&aug);
            if (det_out) *det_out = 0.0;
            return 0; // singular
        }
        if (p != k) {
            for (size_t j = 0; j < cols; ++j) {
                double tmp = M[(size_t)k*cols + j];
                M[(size_t)k*cols + j] = M[(size_t)p*cols + j];
                M[(size_t)p*cols + j] = tmp;
            }
            sign = -sign;
        }
        double pivot = M[(size_t)k*cols + k];
        det *= pivot;

        // Normalize pivot row
        double inv_pivot = 1.0 / pivot;
        for (size_t j = 0; j < cols; ++j) M[(size_t)k*cols + j] *= inv_pivot;

        // Eliminate all other rows
        for (int i = 0; i < n; ++i) {
            if (i == k) continue;
            double f = M[(size_t)i*cols + k];
            if (f == 0.0) continue;
            for (size_t j = 0; j < cols; ++j) {
                M[(size_t)i*cols + j] -= f * M[(size_t)k*cols + j];
            }
        }
    }

    det *= sign;

    // Extract inverse from right half
    *inv_out = mat_create(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            MAT_AT((*inv_out), i, j) = M[(size_t)i*cols + (n + j)];

    if (det_out) *det_out = det;

    free(M);
    mat_free(&aug);
    return 1;
}

void mat_print(const char *label, const Matrix *A, FILE *out) {
    if (label) fprintf(out, "%s\n", label);
    int n = A->n;
    for (int i = 0; i < n; ++i) {
        fprintf(out, "[ ");
        for (int j = 0; j < n; ++j) {
            fprintf(out, "%12.6f", MAT_AT((*A), i, j));
            if (j + 1 < n) fputc(' ', out);
        }
        fprintf(out, " ]\n");
    }
}

int mat_read(Matrix *A, FILE *in) {
    int n = A->n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (fscanf(in, "%lf", &MAT_AT((*A), i, j)) != 1) return 0;
    return 1;
}
