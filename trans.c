/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, r, c, k;
    int tmp[8];

    if (M == 32 && N == 32) {
        for (i = 0; i < N; i += 8) {
            for (j = 0; j < M; j += 8) {
                for (r = i; r < i + 8; ++r) {
                    for (k = 0; k < 8; ++k)
                        tmp[k] = A[r][j + k];
                    for (k = 0; k < 8; ++k)
                        B[j + k][r] = tmp[k];
                }
            }
        }
        return;
    }

    if (M == 64 && N == 64) {
        for (i = 0; i < N; i += 8) {
            for (j = 0; j < M; j += 8) {
                /* 转置左上 4×4，暂存右上 4×4。 */
                for (r = i; r < i + 4; ++r) {
                    for (k = 0; k < 8; ++k)
                        tmp[k] = A[r][j + k];
                    for (k = 0; k < 4; ++k)
                        B[j + k][r] = tmp[k];
                    for (k = 0; k < 4; ++k)
                        B[j + k][r + 4] = tmp[k + 4];
                }

                /* 把暂存的数据移到最终位置，再填入左下块的转置值。 */
                for (c = j; c < j + 4; ++c) {
                    for (k = 0; k < 4; ++k)
                        tmp[k] = A[i + 4 + k][c];
                    for (k = 0; k < 4; ++k)
                        tmp[k + 4] = B[c][i + 4 + k];
                    for (k = 0; k < 4; ++k)
                        B[c][i + 4 + k] = tmp[k];
                    for (k = 0; k < 4; ++k)
                        B[c + 4][i + k] = tmp[k + 4];
                }

                /* 转置剩余的右下 4×4。 */
                for (r = i + 4; r < i + 8; ++r) {
                    for (k = 0; k < 4; ++k)
                        tmp[k] = A[r][j + 4 + k];
                    for (k = 0; k < 4; ++k)
                        B[j + 4 + k][r] = tmp[k];
                }
            }
        }
        return;
    }

    /* 适用于 M=61、N=67，也能处理其他矩形尺寸。 */
    for (i = 0; i < N; i += 16) {
        for (j = 0; j < M; j += 16) {
            for (r = i; r < i + 16 && r < N; ++r) {
                for (c = j; c < j + 16 && c < M; ++c) {
                    B[c][r] = A[r][c];
                }
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

