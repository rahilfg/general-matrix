
#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// Inline control (optional)
#ifdef MAT_INLINE_ON
#  define MAT_INLINE static inline
#else
#  define MAT_INLINE
#endif

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#  define MAT_RESTRICT restrict
#else
#  define MAT_RESTRICT
#endif

typedef struct {
    int n;        // dimension (n x n)
    double *m;    // row-major data, size n*n
} Matrix;

// Memory management
Matrix  mat_create(int n);
Matrix  mat_zero(int n);
Matrix  mat_identity(int n);
Matrix  mat_clone(const Matrix *A);
void    mat_free(Matrix *A);

// Element access helper (row-major)
#define MAT_AT(A,i,j) ((A).m[(size_t)(i)*(size_t)(A).n + (size_t)(j)])

// Predicates / comparisons
int     mat_equal_eps(const Matrix *A, const Matrix *B, double eps);
int     mat_is_identity_eps(const Matrix *A, double eps);

// Basic operations (return new matrices)
Matrix  mat_add(const Matrix *A, const Matrix *B);
Matrix  mat_sub(const Matrix *A, const Matrix *B);
Matrix  mat_scalar(const Matrix *A, double k);
Matrix  mat_mul(const Matrix *A, const Matrix *B);
Matrix  mat_transpose(const Matrix *A);

// Advanced
double  mat_trace(const Matrix *A);
double  mat_det(const Matrix *A);                     // via elimination (partial pivoting)
int     mat_inverse(const Matrix *A, Matrix *inv_out, double *det_out); // returns 1 on success

// I/O helpers (simple text format)
int     mat_load_file(const char *path, Matrix *A_out, Matrix *B_out); // returns 1 on success
void    mat_print(const char *label, const Matrix *A, FILE *out);
int     mat_read(Matrix *A, FILE *in); // reads n*n doubles into pre-sized matrix

#ifdef __cplusplus
}
#endif

#endif // MATRIX_H
