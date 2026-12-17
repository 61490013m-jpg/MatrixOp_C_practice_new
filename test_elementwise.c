#include <stdio.h>
#include "matrixOp.h"

// 矩陣元素相乘測試：驗證逐元素相乘結果
int main(void) {
    int failures = 0;

    // 測試 1：2x3 矩陣元素相乘
    // A = [1 2 3]   B = [2 2 2]   A*B = [2 4 6]
    //     [4 5 6]       [1 1 1]       [4 5 6]
    float A[6] = {1, 2, 3, 4, 5, 6};
    float B[6] = {2, 2, 2, 1, 1, 1};
    float result[6] = {0};
    float expected[6] = {2, 4, 6, 4, 5, 6};
    MatrixElementWiseMultiplication(A, B, result, 2, 3);
    for (int i = 0; i < 6; i++) {
        if (result[i] != expected[i]) {
            printf("FAIL: result[%d] = %.2f，預期 %.2f\n", i, result[i], expected[i]);
            failures++;
        }
    }

    // 測試 2：含負數與零的 2x2 矩陣
    // A = [-1  0]   B = [ 2 -3]   A*B = [-2  0]
    //     [ 3  4]       [ 1  0]       [ 3  0]
    float C[4] = {-1, 0, 3, 4};
    float D[4] = {2, -3, 1, 0};
    float prod[4] = {0};
    float expectedProd[4] = {-2, 0, 3, 0};
    MatrixElementWiseMultiplication(C, D, prod, 2, 2);
    for (int i = 0; i < 4; i++) {
        if (prod[i] != expectedProd[i]) {
            printf("FAIL: prod[%d] = %.2f，預期 %.2f\n", i, prod[i], expectedProd[i]);
            failures++;
        }
    }

    if (failures == 0) {
        printf("所有元素相乘測試通過！\n");
        return 0;
    }
    printf("%d 個測試失敗\n", failures);
    return 1;
}
