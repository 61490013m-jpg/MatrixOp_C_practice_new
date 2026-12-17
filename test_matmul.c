#include <stdio.h>
#include "matrixOp.h"

// 矩陣乘法測試：驗證 (m x n) * (n x p) = (m x p) 的結果
int main(void) {
    int failures = 0;

    // 測試 1：2x3 * 3x2 = 2x2
    // A = [1 2 3]   B = [ 9  6]   A*B = [ 46   32]
    //     [4 5 6]       [ 8  7]       [118   83]
    //     [ 7  4]
    float A[6] = {1, 2, 3, 4, 5, 6};
    float B[6] = {9, 6, 8, 7, 7, 4};
    float result[4] = {0};
    float expected[4] = {46, 32, 118, 83};
    MatrixMultiplication(A, B, result, 2, 3, 2);
    for (int i = 0; i < 4; i++) {
        if (result[i] != expected[i]) {
            printf("FAIL: result[%d] = %.2f，預期 %.2f\n", i, result[i], expected[i]);
            failures++;
        }
    }

    // 測試 2：3x1 * 1x3 = 3x3（外積）
    // A = [1]     B = [2 4 6]   A*B = [ 2  4  6]
    //     [2]             [ 4  8 12]
    //     [3]             [ 6 12 18]
    float C[3] = {1, 2, 3};
    float D[3] = {2, 4, 6};
    float outer[9] = {0};
    float expectedOuter[9] = {2, 4, 6, 4, 8, 12, 6, 12, 18};
    MatrixMultiplication(C, D, outer, 3, 1, 3);
    for (int i = 0; i < 9; i++) {
        if (outer[i] != expectedOuter[i]) {
            printf("FAIL: outer[%d] = %.2f，預期 %.2f\n", i, outer[i], expectedOuter[i]);
            failures++;
        }
    }

    // 測試 3：1x1 * 1x1（純量乘法）
    float E[1] = {3};
    float F[1] = {5};
    float scalar[1] = {0};
    MatrixMultiplication(E, F, scalar, 1, 1, 1);
    if (scalar[0] != 15) {
        printf("FAIL: scalar = %.2f，預期 15\n", scalar[0]);
        failures++;
    }

    if (failures == 0) {
        printf("所有矩陣乘法測試通過！\n");
        return 0;
    }
    printf("%d 個測試失敗\n", failures);
    return 1;
}
