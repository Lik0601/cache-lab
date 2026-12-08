/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, col;
    int sums[3][4];
    int a0, a1, a2, value;

    for (i = 0; i + 2 < N; i += 3) {
        for (j = 0; j < N; j += 4) {
            for (col = 0; col < 4 && j + col < N; ++col) {
                sums[0][col] = 0;
                sums[1][col] = 0;
                sums[2][col] = 0;
            }

            for (k = 0; k < M; ++k) {
                a0 = A[i][k];
                a1 = A[i + 1][k];
                a2 = A[i + 2][k];

                for (col = 0; col < 4 && j + col < N; ++col) {
                    value = B[k][j + col];
                    sums[0][col] += a0 * value;
                    sums[1][col] += a1 * value;
                    sums[2][col] += a2 * value;
                }
            }

            for (col = 0; col < 4 && j + col < N; ++col) {
                C[i][j + col] = sums[0][col];
                C[i + 1][j + col] = sums[1][col];
                C[i + 2][j + col] = sums[2][col];
            }
        }
    }

    for (; i < N; i += 2) {
        for (j = 0; j < N; j += 4) {
            for (col = 0; col < 4 && j + col < N; ++col) {
                sums[0][col] = 0;
                sums[1][col] = 0;
            }

            for (k = 0; k < M; ++k) {
                a0 = A[i][k];
                a1 = i + 1 < N ? A[i + 1][k] : 0;

                for (col = 0; col < 4 && j + col < N; ++col) {
                    value = B[k][j + col];
                    sums[0][col] += a0 * value;
                    sums[1][col] += a1 * value;
                }
            }

            for (col = 0; col < 4 && j + col < N; ++col) {
                C[i][j + col] = sums[0][col];
                if (i + 1 < N)
                    C[i + 1][j + col] = sums[1][col];
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
