
#ifndef MATRIX3X3_H
#define MATRIX3X3_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define M3_SIZE 3

typedef struct {
    double m[M3_SIZE][M3_SIZE];
} Matrix3x3;

// Constructors / utilities
Matrix3x3 m3_identity(void);
Matrix3x3 m3_zero(void);
int        m3_equal_eps(const Matrix3x3 *a, const Matrix3x3 *b, double eps);
int        m3_is_identity_eps(const Matrix3x3 *a, double eps);

// Basic ops
Matrix3x3 m3_add(const Matrix3x3 *a, const Matrix3x3 *b);
Matrix3x3 m3_sub(const Matrix3x3 *a, const Matrix3x3 *b);
Matrix3x3 m3_scalar(const Matrix3x3 *a, double k);
Matrix3x3 m3_mul(const Matrix3x3 *a, const Matrix3x3 *b);
Matrix3x3 m3_transpose(const Matrix3x3 *a);

// Advanced
double    m3_trace(const Matrix3x3 *a);
double    m3_det(const Matrix3x3 *a);
int       m3_inverse(const Matrix3x3 *a, Matrix3x3 *inv_out, double *det_out);

// I/O helpers
void      m3_print(const char *label, const Matrix3x3 *a, FILE *out);
int       m3_read(Matrix3x3 *a, FILE *in);

#ifdef __cplusplus
}
#endif

#endif // MATRIX3X3_H
