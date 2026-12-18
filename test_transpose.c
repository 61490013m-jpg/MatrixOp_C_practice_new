#include <stdio.h>
#include "matrixOp.h"

// 矩陣轉置測試：驗證 2x3 與 3x2 矩陣的轉置結果
int main(void) {
    int failures = 0;

    // 測試 1：2x3 矩陣轉置為 3x2
    // A = [1 2 3]    A^T = [1 4]
    //     [4 5 6]         [2 5]
    //                     [3 6]
    float A[6] = {1, 2, 3, 4, 5, 6};
    float AT[6] = {0};
    float expectedAT[6] = {1, 4, 2, 5, 3, 6};
    MatrixTranspose(A, AT, 2, 3);
    for (int i = 0; i < 6; i++) {
        if (AT[i] != expectedAT[i]) {
            printf("FAIL: AT[%d] = %.2f，預期 %.2f\n", i, AT[i], expectedAT[i]);
            failures++;
        }
    }

    // 測試 2：3x2 矩陣轉置為 2x3
    // B = [1 2]    B^T = [1 3 5]
    //     [3 4]          [2 4 6]
    //     [5 6]
    float B[6] = {1, 2, 3, 4, 5, 6};
    float BT[6] = {0};
    float expectedBT[6] = {1, 3, 5, 2, 4, 6};
    MatrixTranspose(B, BT, 3, 2);
    for (int i = 0; i < 6; i++) {
        if (BT[i] != expectedBT[i]) {
            printf("FAIL: BT[%d] = %.2f，預期 %.2f\n", i, BT[i], expectedBT[i]);
            failures++;
        }
    }

    if (failures == 0) {
        printf("所有轉置測試通過！\n");
        return 0;
    }
    printf("%d 個測試失敗\n", failures);
    return 1;
}
