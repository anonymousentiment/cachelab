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
    int i, j, ii, t;
    int a0, a1, a2, a3, a4, a5, a6, a7;
    int s0, s1, s2, s3;

    if (N == 64 && M == 64) {
        for (i = 0; i < 64; i += 8) {
            for (j = 0; j < 64; j += 8) {
                for (ii = 0; ii < 4; ii++) {
                    a0 = A[i + ii][j];     a1 = A[i + ii][j + 1];
                    a2 = A[i + ii][j + 2]; a3 = A[i + ii][j + 3];
                    a4 = A[i + ii][j + 4]; a5 = A[i + ii][j + 5];
                    a6 = A[i + ii][j + 6]; a7 = A[i + ii][j + 7];

                    B[j][ii + i] = a0;     B[j + 1][ii + i] = a1;
                    B[j + 2][ii + i] = a2; B[j + 3][ii + i] = a3;
                    B[j][ii + i + 4] = a4;     B[j + 1][ii + i + 4] = a5;
                    B[j + 2][ii + i + 4] = a6; B[j + 3][ii + i + 4] = a7;
                }
                for (t = 0; t < 4; t++) {
                    s0 = B[j + t][i + 4]; s1 = B[j + t][i + 5];
                    s2 = B[j + t][i + 6]; s3 = B[j + t][i + 7];

                    a0 = A[i + 4][j + t];     a1 = A[i + 5][j + t];
                    a2 = A[i + 6][j + t];     a3 = A[i + 7][j + t];
                    a4 = A[i + 4][j + 4 + t]; a5 = A[i + 5][j + 4 + t];
                    a6 = A[i + 6][j + 4 + t]; a7 = A[i + 7][j + 4 + t];

                    B[j + t][i + 4] = a0; B[j + t][i + 5] = a1;
                    B[j + t][i + 6] = a2; B[j + t][i + 7] = a3;

                    B[j + 4 + t][i]     = s0; B[j + 4 + t][i + 1] = s1;
                    B[j + 4 + t][i + 2] = s2; B[j + 4 + t][i + 3] = s3;

                    B[j + 4 + t][i + 4] = a4; B[j + 4 + t][i + 5] = a5;
                    B[j + 4 + t][i + 6] = a6; B[j + 4 + t][i + 7] = a7;
                }
            }
        }
        return;
    }


    for (i = 0; i < N; i += 8) {
        for (j = 0; j < M; j += 8) {
            for (ii = i; ii < i + 8 && ii < N; ii++) {
                a0 = A[ii][j];
                a1 = (j + 1 < M) ? A[ii][j + 1] : 0;
                a2 = (j + 2 < M) ? A[ii][j + 2] : 0;
                a3 = (j + 3 < M) ? A[ii][j + 3] : 0;
                a4 = (j + 4 < M) ? A[ii][j + 4] : 0;
                a5 = (j + 5 < M) ? A[ii][j + 5] : 0;
                a6 = (j + 6 < M) ? A[ii][j + 6] : 0;
                a7 = (j + 7 < M) ? A[ii][j + 7] : 0;

                if (j + 0 < M) B[j][ii] = a0;
                if (j + 1 < M) B[j + 1][ii] = a1;
                if (j + 2 < M) B[j + 2][ii] = a2;
                if (j + 3 < M) B[j + 3][ii] = a3;
                if (j + 4 < M) B[j + 4][ii] = a4;
                if (j + 5 < M) B[j + 5][ii] = a5;
                if (j + 6 < M) B[j + 6][ii] = a6;
                if (j + 7 < M) B[j + 7][ii] = a7;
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

