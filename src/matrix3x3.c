
#include <stdio.h>
#include <math.h>
#include "matrix3x3.h"

#ifndef M3_EPS_DEFAULT
#define M3_EPS_DEFAULT 1e-9
#endif

Matrix3x3 m3_identity(void) {
    Matrix3x3 r = {0};
    for (int i = 0; i < M3_SIZE; ++i) r.m[i][i] = 1.0;
    return r;
}

Matrix3x3 m3_zero(void) {
    Matrix3x3 r = {0};
    return r;
}

int m3_equal_eps(const Matrix3x3 *a, const Matrix3x3 *b, double eps) {
    for (int i = 0; i < M3_SIZE; ++i)
        for (int j = 0; j < M3_SIZE; ++j)
            if (fabs(a->m[i][j] - b->m[i][j]) > eps)
                return 0;
    return 1;
}

int m3_is_identity_eps(const Matrix3x3 *a, double eps) {
    for (int i = 0; i < M3_SIZE; ++i) {
        for (int j = 0; j < M3_SIZE; ++j) {
            double target = (i == j) ? 1.0 : 0.0;
            if (fabs(a->m[i][j] - target) > eps)
                return 0;
        }
    }
    return 1;
}

Matrix3x3 m3_add(const Matrix3x3 *a, const Matrix3x3 *b) {
    Matrix3x3 r;
    for (int i = 0; i < M3_SIZE; ++i)
        for (int j = 0; j < M3_SIZE; ++j)
            r.m[i][j] = a->m[i][j] + b->m[i][j];
    return r;
}

Matrix3x3 m3_sub(const Matrix3x3 *a, const Matrix3x3 *b) {
    Matrix3x3 r;
    for (int i = 0; i < M3_SIZE; ++i)
        for (int j = 0; j < M3_SIZE; ++j)
            r.m[i][j] = a->m[i][j] - b->m[i][j];
    return r;
}

Matrix3x3 m3_scalar(const Matrix3x3 *a, double k) {
    Matrix3x3 r;
    for (int i = 0; i < M3_SIZE; ++i)
        for (int j = 0; j < M3_SIZE; ++j)
            r.m[i][j] = a->m[i][j] * k;
    return r;
}

Matrix3x3 m3_mul(const Matrix3x3 *a, const Matrix3x3 *b) {
    Matrix3x3 r = {0};
    for (int i = 0; i < M3_SIZE; ++i) {
        for (int j = 0; j < M3_SIZE; ++j) {
            double sum = 0.0;
            for (int k = 0; k < M3_SIZE; ++k)
                sum += a->m[i][k] * b->m[k][j];
            r.m[i][j] = sum;
        }
    }
    return r;
}

Matrix3x3 m3_transpose(const Matrix3x3 *a) {
    Matrix3x3 r;
    for (int i = 0; i < M3_SIZE; ++i)
        for (int j = 0; j < M3_SIZE; ++j)
            r.m[i][j] = a->m[j][i];
    return r;
}

double m3_trace(const Matrix3x3 *a) {
    return a->m[0][0] + a->m[1][1] + a->m[2][2];
}

double m3_det(const Matrix3x3 *a) {
    // Rule of Sarrus / cofactor expansion
    double d = 0.0;
    d += a->m[0][0] * (a->m[1][1]*a->m[2][2] - a->m[1][2]*a->m[2][1]);
    d -= a->m[0][1] * (a->m[1][0]*a->m[2][2] - a->m[1][2]*a->m[2][0]);
    d += a->m[0][2] * (a->m[1][0]*a->m[2][1] - a->m[1][1]*a->m[2][0]);
    return d;
}

static void cofactors(const Matrix3x3 *a, Matrix3x3 *cof) {
    cof->m[0][0] =  (a->m[1][1]*a->m[2][2] - a->m[1][2]*a->m[2][1]);
    cof->m[0][1] = -(a->m[1][0]*a->m[2][2] - a->m[1][2]*a->m[2][0]);
    cof->m[0][2] =  (a->m[1][0]*a->m[2][1] - a->m[1][1]*a->m[2][0]);

    cof->m[1][0] = -(a->m[0][1]*a->m[2][2] - a->m[0][2]*a->m[2][1]);
    cof->m[1][1] =  (a->m[0][0]*a->m[2][2] - a->m[0][2]*a->m[2][0]);
    cof->m[1][2] = -(a->m[0][0]*a->m[2][1] - a->m[0][1]*a->m[2][0]);

    cof->m[2][0] =  (a->m[0][1]*a->m[1][2] - a->m[0][2]*a->m[1][1]);
    cof->m[2][1] = -(a->m[0][0]*a->m[1][2] - a->m[0][2]*a->m[1][0]);
    cof->m[2][2] =  (a->m[0][0]*a->m[1][1] - a->m[0][1]*a->m[1][0]);
}

int m3_inverse(const Matrix3x3 *a, Matrix3x3 *inv_out, double *det_out) {
    double det = m3_det(a);
    if (det_out) *det_out = det;
    if (fabs(det) < M3_EPS_DEFAULT) {
        return 0; // singular
    }
    Matrix3x3 cof, adjT;
    cofactors(a, &cof);
    // adjugate is transpose of cofactor matrix
    adjT = m3_transpose(&cof);
    double inv_det = 1.0 / det;
    *inv_out = m3_scalar(&adjT, inv_det);
    return 1;
}

void m3_print(const char *label, const Matrix3x3 *a, FILE *out) {
    if (label) fprintf(out, "%s\n", label);
    for (int i = 0; i < M3_SIZE; ++i) {
        fprintf(out, "[ ");
        for (int j = 0; j < M3_SIZE; ++j) {
            fprintf(out, "%10.6f", a->m[i][j]);
            if (j + 1 < M3_SIZE) fputc(' ', out);
        }
        fprintf(out, " ]\n");
    }
}

int m3_read(Matrix3x3 *a, FILE *in) {
    for (int i = 0; i < M3_SIZE; ++i) {
        for (int j = 0; j < M3_SIZE; ++j) {
            if (fscanf(in, "%lf", &a->m[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}
