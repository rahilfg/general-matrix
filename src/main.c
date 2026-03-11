
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"

static void usage(const char *prog) {
    printf("Usage: %s [-f <file>]\n", prog);
}

static void read_matrix_or_demo(Matrix *A, const char *name) {
    printf("Enter %d×%d values for %s (row-major), or type 'd' for a demo matrix:\n", A->n, A->n, name);
    fflush(stdout);

    int c = getchar();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = getchar();

    if (c == 'd' || c == 'D') {
        for (int i = 0; i < A->n; ++i) {
            for (int j = 0; j < A->n; ++j) {
                if (strcmp(name, "A") == 0) {
                    MAT_AT((*A), i, j) = (i == j) ? 1.0 : (i + j + 1);
                } else {
                    MAT_AT((*A), i, j) = (i + 1 == A->n && j + 1 == A->n) ? (double)A->n : (i == j ? 2.0 : (j + 1));
                }
            }
        }
        while (c != '\n' && c != EOF) c = getchar();
        printf("Using demo %s.\n", name);
        return;
    } else {
        ungetc(c, stdin);
    }

    printf("Format: %d numbers per row, %d rows\n> ", A->n, A->n);
    if (!mat_read(A, stdin)) {
        fprintf(stderr, "Failed to read matrix %s.\n", name);
        exit(1);
    }
}

static void print_menu(void) {
    puts("\n==== N×N Matrix Operations ====");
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

int main(int argc, char **argv) {
    const char *file = NULL;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-f") == 0 && i+1 < argc) { file = argv[++i]; }
        else { usage(argv[0]); return 1; }
    }

    Matrix A, B;

    if (file) {
        if (!mat_load_file(file, &A, &B)) { fprintf(stderr, "Failed to load matrices from %s\n", file); return 1; }
        printf("Loaded matrices from %s (N=%d)\n", file, A.n);
    } else {
        int n;
        printf("Enter N (size of square matrices): ");
        if (scanf("%d", &n) != 1 || n <= 0) { puts("Invalid N"); return 1; }
        int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
        A = mat_zero(n);
        B = mat_zero(n);
        read_matrix_or_demo(&A, "A");
        read_matrix_or_demo(&B, "B");
    }

    int choice;
    for (;;) {
        print_menu();
        printf("Select: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 0) break;
        if (choice == 1) {
            Matrix C = mat_add(&A, &B); mat_print("A + B:", &C, stdout); mat_free(&C);
        } else if (choice == 2) {
            Matrix C = mat_sub(&A, &B); mat_print("A - B:", &C, stdout); mat_free(&C);
        } else if (choice == 3) {
            Matrix C = mat_mul(&A, &B); mat_print("A * B:", &C, stdout); mat_free(&C);
        } else if (choice == 4) {
            double k; printf("k = "); if (scanf("%lf", &k) != 1) { puts("Invalid k"); continue; }
            Matrix C = mat_scalar(&A, k); mat_print("k * A:", &C, stdout); mat_free(&C);
        } else if (choice == 5) {
            Matrix T = mat_transpose(&A); mat_print("transpose(A):", &T, stdout); mat_free(&T);
        } else if (choice == 6) {
            double tr = mat_trace(&A); double det = mat_det(&A);
            printf("trace(A) = %.6f, det(A) = %.6f\n", tr, det);
        } else if (choice == 7) {
            Matrix inv; double det;
            if (mat_inverse(&A, &inv, &det)) {
                printf("det(A) = %.6f\n", det);
                mat_print("inverse(A):", &inv, stdout);
                Matrix Icheck = mat_mul(&A, &inv);
                mat_print("A * inverse(A) (should be I):", &Icheck, stdout);
                mat_free(&Icheck);
                mat_free(&inv);
            } else {
                puts("A is singular; inverse does not exist.");
            }
        } else if (choice == 8) {
            printf("A is %sidentity (eps=1e-9).\n", mat_is_identity_eps(&A, 1e-9) ? "" : "not ");
        } else if (choice == 9) {
            double eps; printf("eps = "); if (scanf("%lf", &eps) != 1) { puts("Invalid eps"); continue; }
            printf("A and B are %sequal within eps.\n", mat_equal_eps(&A, &B, eps) ? "" : "not ");
        } else {
            puts("Unknown choice.");
        }
    }

    puts("Bye.");
    mat_free(&A); mat_free(&B);
    return 0;
}
