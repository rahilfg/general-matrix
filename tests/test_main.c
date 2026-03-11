
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "matrix.h"

static int tests_run = 0;
static int tests_failed = 0;

#define ASSERT_TRUE(cond, msg) do { \
    ++tests_run; \
    if (!(cond)) { ++tests_failed; printf("[FAIL] %s (line %d)\n", msg, __LINE__); } \
} while(0)

static int approx(double a, double b) { return fabs(a-b) < 1e-7; }

static void test_identity_inverse(void) {
    Matrix I = mat_identity(4);
    Matrix inv; double det;
    int ok = mat_inverse(&I, &inv, &det);
    ASSERT_TRUE(ok, "inverse(I) exists");
    ASSERT_TRUE(approx(det, 1.0), "det(I) == 1");
    ASSERT_TRUE(mat_is_identity_eps(&inv, 1e-9), "inverse(I) == I");
    mat_free(&I); mat_free(&inv);
}

static void test_mul_inverse(void) {
    Matrix A = mat_zero(3);
    // A = [[1,2,3],[0,1,4],[5,6,0]]
    double vals[] = {1,2,3, 0,1,4, 5,6,0};
    for (int i=0;i<3;i++) for(int j=0;j<3;j++) MAT_AT(A,i,j) = vals[i*3+j];

    Matrix inv; double det;
    int ok = mat_inverse(&A, &inv, &det);
    ASSERT_TRUE(ok, "inverse(A) exists");
    ASSERT_TRUE(fabs(det) > 1e-9, "det(A) != 0");

    Matrix Icheck = mat_mul(&A, &inv);
    ASSERT_TRUE(mat_is_identity_eps(&Icheck, 1e-6), "A * inv(A) == I (eps=1e-6)");

    mat_free(&A); mat_free(&inv); mat_free(&Icheck);
}

static void test_add_sub(void) {
    int n = 5;
    Matrix A = mat_zero(n), B = mat_zero(n);
    for (int i=0;i<n;i++) for(int j=0;j<n;j++) {
        MAT_AT(A,i,j) = i+j; MAT_AT(B,i,j) = i==j ? 1.0 : 0.0;
    }
    Matrix C = mat_add(&A,&B);
    Matrix D = mat_sub(&C,&B);
    ASSERT_TRUE(mat_equal_eps(&A,&D,1e-12), "(A+B)-B == A");
    mat_free(&A); mat_free(&B); mat_free(&C); mat_free(&D);
}

int main(void) {
    test_identity_inverse();
    test_mul_inverse();
    test_add_sub();
    printf("Tests run: %d, failed: %d\n", tests_run, tests_failed);
    return tests_failed ? 1 : 0;
}
