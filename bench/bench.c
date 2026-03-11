
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix.h"

static double frand(void) {
    return (double)rand() / (double)RAND_MAX - 0.5; // [-0.5, 0.5]
}

static double seconds_since(clock_t c0, clock_t c1) {
    return (double)(c1 - c0) / (double)CLOCKS_PER_SEC;
}

int main(void) {
    int N = 128; int REPEAT = 4;
    const char *n_env = getenv("BENCH_N");
    const char *r_env = getenv("REPEAT");
    if (n_env) N = atoi(n_env);
    if (r_env) REPEAT = atoi(r_env);

    printf("BENCH: N=%d, REPEAT=%d\n", N, REPEAT);

    srand(0);
    Matrix A = mat_zero(N), B = mat_zero(N);
    for (int i=0;i<N;i++) for(int j=0;j<N;j++) {
        MAT_AT(A,i,j) = frand();
        MAT_AT(B,i,j) = frand();
    }

    // Multiply
    double t_mul = 0.0;
    for (int r=0; r<REPEAT; ++r) {
        clock_t c0 = clock();
        Matrix C = mat_mul(&A, &B);
        clock_t c1 = clock();
        t_mul += seconds_since(c0, c1);
        mat_free(&C);
    }

    // Inverse (on a smaller N for practicality)
    int M = (N > 128 ? 128 : N);
    Matrix S = mat_zero(M);
    for (int i=0;i<M;i++) for(int j=0;j<M;j++) MAT_AT(S,i,j) = frand();

    double t_inv = 0.0; int ok_count=0;
    for (int r=0; r<REPEAT; ++r) {
        clock_t c0 = clock();
        Matrix inv; double det; int ok = mat_inverse(&S, &inv, &det);
        clock_t c1 = clock();
        t_inv += seconds_since(c0, c1);
        ok_count += ok;
        if (ok) mat_free(&inv);
    }

    printf("avg mul time: %.6f s, avg inv time (M=%d): %.6f s, ok=%d/%d\n", t_mul/REPEAT, M, t_inv/REPEAT, ok_count, REPEAT);

    mat_free(&A); mat_free(&B); mat_free(&S);
    return 0;
}
