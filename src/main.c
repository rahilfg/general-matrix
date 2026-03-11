
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix3x3.h"

static void read_matrix_or_demo(Matrix3x3 *A, const char *name) {
    printf("Enter 9 values for %s (row-major), or type 'd' for a demo matrix:\n", name);
    fflush(stdout);

    // Peek first non-space char
    int c = getchar();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = getchar();

    if (c == 'd' || c == 'D') {
        // Provide a demo matrix depending on name
        if (strcmp(name, "A") == 0) {
            *A = (Matrix3x3){ .m = {{1,2,3},{0,1,4},{5,6,0}} };
        } else {
            *A = (Matrix3x3){ .m = {{-2,1,0},{3,0,0},{1,4,5}} };
        }
        // consume rest of the line
        while (c != '\n' && c != EOF) c = getchar();
        printf("Using demo %s.\n", name);
        return;
    } else {
        ungetc(c, stdin);
    }

    printf("Format: a11 a12 a13 a21 a22 a23 a31 a32 a33\n> ");
    if (!m3_read(A, stdin)) {
        fprintf(stderr, "Failed to read matrix %s.\n", name);
        exit(1);
    }
}

static void print_menu(void) {
    puts("\n==== 3x3 Matrix Operations ====");
    puts("1) A + B");
    puts("2) A - B");
    puts("3) A * B");
    puts("4) k * A (scalar)");
    puts("5) transpose(A)");
    puts("6) trace(A), det(A)");
    puts("7) inverse(A) if exists");
    puts("8) identity check for A");
    puts("9) equality check A == B (with eps)");
    puts("0) Exit");
}

int main(void) {
    Matrix3x3 A, B;
    read_matrix_or_demo(&A, "A");
    read_matrix_or_demo(&B, "B");

    int choice;
    for (;;) {
        print_menu();
        printf("Select: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 0) break;
        if (choice == 1) {
            Matrix3x3 C = m3_add(&A, &B);
            m3_print("A + B:", &C, stdout);
        } else if (choice == 2) {
            Matrix3x3 C = m3_sub(&A, &B);
            m3_print("A - B:", &C, stdout);
        } else if (choice == 3) {
            Matrix3x3 C = m3_mul(&A, &B);
            m3_print("A * B:", &C, stdout);
        } else if (choice == 4) {
            double k; printf("k = ");
            if (scanf("%lf", &k) != 1) { puts("Invalid k"); continue; }
            Matrix3x3 C = m3_scalar(&A, k);
            m3_print("k * A:", &C, stdout);
        } else if (choice == 5) {
            Matrix3x3 T = m3_transpose(&A);
            m3_print("transpose(A):", &T, stdout);
        } else if (choice == 6) {
            double tr = m3_trace(&A);
            double det = m3_det(&A);
            printf("trace(A) = %.6f, det(A) = %.6f\n", tr, det);
        } else if (choice == 7) {
            Matrix3x3 inv; double det;
            if (m3_inverse(&A, &inv, &det)) {
                printf("det(A) = %.6f\n", det);
                m3_print("inverse(A):", &inv, stdout);
                Matrix3x3 Icheck = m3_mul(&A, &inv);
                m3_print("A * inverse(A) (should be I):", &Icheck, stdout);
            } else {
                puts("A is singular; inverse does not exist.");
            }
        } else if (choice == 8) {
            Matrix3x3 I = m3_identity();
            printf("A is %sidentity (eps=1e-9).\n", m3_equal_eps(&A, &I, 1e-9) ? "" : "not ");
        } else if (choice == 9) {
            double eps; printf("eps = ");
            if (scanf("%lf", &eps) != 1) { puts("Invalid eps"); continue; }
            printf("A and B are %sequal within eps.\n", m3_equal_eps(&A, &B, eps) ? "" : "not ");
        } else {
            puts("Unknown choice.");
        }
    }

    puts("Bye.");
    return 0;
}
