/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int m = matSize;
    int n = matColSize[0];

    // If total elements don't match, return the original matrix dimensions and data
    if (m * n != r * c) {
        *returnSize = m;
        *returnColumnSizes = (int*)malloc(m * sizeof(int));
        int** orig = (int**)malloc(m * sizeof(int*));
        for (int i = 0; i < m; i++) {
            (*returnColumnSizes)[i] = n;
            orig[i] = (int*)malloc(n * sizeof(int));
            for (int j = 0; j < n; j++) {
                orig[i][j] = mat[i][j];
            }
        }
        return orig;
    }

    // Allocate the reshaped r x c matrix
    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** result = (int**)malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        result[i] = (int*)malloc(c * sizeof(int));
    }

    // Map each 1D index k to both the original (m x n) and reshaped (r x c) coordinates
    for (int k = 0; k < m * n; k++) {
        result[k / c][k % c] = mat[k / n][k % n];
    }

    return result;
}