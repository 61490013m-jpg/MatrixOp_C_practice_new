#include <stdio.h>
#include "matrixOp.h"

/**
 * 矩陣轉置
 * B[i][j] = A[j][i]
 */
void MatrixTranspose(const float* matrixA, float* matrixB, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // 轉置：輸出矩陣的 [j][i] = 輸入矩陣的 [i][j]
            matrixB[j * rows + i] = matrixA[i * cols + j];
        }
    }
}

void MatrixAddition(float* matrixA, float* matrixB, float* result, int rows, int cols) {
    for (int i = 0; i < rows * cols; i++) {
        result[i] = matrixA[i] + matrixB[i];
    }
}

/**
 * 矩陣乘法
 * result[i][j] = sum(A[i][k] * B[k][j]) for k = 0 to n-1
 */
void MatrixMultiplication(const float* matrixA, const float* matrixB, float* result, int m, int n, int p) {
    // 初始化結果矩陣為 0
    for (int i = 0; i < m * p; i++) {
        result[i] = 0.0f;
    }

    // 矩陣乘法核心演算法
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            float sum = 0.0f;
            for (int k = 0; k < n; k++) {
                sum += matrixA[i * n + k] * matrixB[k * p + j];
            }
            result[i * p + j] = sum;
        }
    }
}

/**
 * 矩陣元素相乘（逐元素相乘）
 * result[i][j] = A[i][j] * B[i][j]
 */
void MatrixElementWiseMultiplication(const float* matrixA, const float* matrixB, float* result, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int idx = i * cols + j;
            result[idx] = matrixA[idx] * matrixB[idx];
        }
    }
}

void MatrixDet2x2(float* matrixA, float* result) {
    // 2x2 行列式: det = a*d - b*c
    // matrixA = [a, b, c, d] (row-major: [a b; c d])
    *result = matrixA[0] * matrixA[3] - matrixA[1] * matrixA[2];
}

void MatrixDet3x3(float* matrixA, float* result) {
    // 3x3 行列式（沿第一列展開）:
    // |a b c|
    // |d e f|  det = a(ei-fh) - b(di-fg) + c(dh-eg)
    // |g h i|
    float a = matrixA[0], b = matrixA[1], c = matrixA[2];
    float d = matrixA[3], e = matrixA[4], f = matrixA[5];
    float g = matrixA[6], h = matrixA[7], i = matrixA[8];

    *result = a * (e * i - f * h)
            - b * (d * i - f * g)
            + c * (d * h - e * g);
}

void MatrixAdjoint3x3(float* matrixA, float* result) {
    // 3x3 伴隨矩陣（Adj ugente）= 餘子矩陣的轉置
    // result[i][j] = cofactor(j, i)（注意轉置：行列交換）
    float a = matrixA[0], b = matrixA[1], c = matrixA[2];
    float d = matrixA[3], e = matrixA[4], f = matrixA[5];
    float g = matrixA[6], h = matrixA[7], i = matrixA[8];

    // Cofactor matrix (C[i][j] = (-1)^(i+j) * minor(i,j))
    // 然後轉置 => Adj = C^T

    // Row 0 of adj = C column 0
    result[0] =  (e * i - f * h);   // C(0,0)
    result[1] = -((b * i) - (c * h)); // C(1,0) transposed -> C(0,1)
    result[2] =  ((b * f) - (c * e)); // C(2,0) transposed -> C(0,2)

    // Row 1 of adj = C column 1
    result[3] = -((d * i) - (f * g)); // C(0,1)
    result[4] =  ((a * i) - (c * g)); // C(1,1)
    result[5] = -((a * f) - (c * d)); // C(2,1)

    // Row 2 of adj = C column 2
    result[6] =  ((d * h) - (e * g)); // C(0,2)
    result[7] = -((a * h) - (b * g)); // C(1,2)
    result[8] =  ((a * e) - (b * d)); // C(2,2)
}

void MatrixPseudoInverse3x3(float* matrixA, float* result) {
    // 3x3 偽反矩陣（本練習採簡化版，重用 Det3x3 → Adj3x3 → Inv 鏈）：
    // - 非奇異矩陣 (det != 0)：PInv = Inv = (1/det) * Adj，
    //   此時偽反矩陣與反矩陣相同。
    // - 奇異矩陣 (det == 0)：不存在反矩陣；完整的 Moore-Penrose
    //   偽反矩陣需借助 SVD 或最小平方（法方程）求解，超出本練習範圍，
    //   因此印出警告並將結果填 0。
    float det;
    MatrixDet3x3(matrixA, &det);

    if (det == 0) {
        printf("Warning: matrix is singular (det=0); full Moore-Penrose "
               "pseudo-inverse requires SVD/least squares, result set to 0.\n");
        for (int i = 0; i < 9; i++) result[i] = 0;
        return;
    }

    // 非奇異：直接重用已完成的 Inv 鏈
    MatrixInverse3x3(matrixA, result);
}

void MatrixInverse3x3(float* matrixA, float* result) {
    // 3x3 反矩陣: Inv = (1/det) * Adj
    float det;
    MatrixDet3x3(matrixA, &det);

    if (det == 0) {
        // 奇異矩陣，無反矩陣
        printf("Error: matrix is singular (det=0), no inverse.\n");
        for (int i = 0; i < 9; i++) result[i] = 0;
        return;
    }

    float adj[9];
    MatrixAdjoint3x3(matrixA, adj);

    for (int i = 0; i < 9; i++) {
        result[i] = adj[i] / det;
    }
}

int main(void) {
    // ===== 測試矩陣加法 (3x3) =====
    float A[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    float B[9] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    float result[9];

    MatrixAddition(A, B, result, 3, 3);

    printf("Matrix A + Matrix B =\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%.1f\t", result[i * 3 + j]);
        }
        printf("\n");
    }

    // ===== 測試 Det(2x2) =====
    float mat2x2[4] = {3, 8, 4, 6};
    float det2;
    MatrixDet2x2(mat2x2, &det2);
    printf("Det(2x2) of [3 8; 4 6] = %.1f\n", det2);

    // ===== 測試 Det(3x3) =====
    // |6  1  1|
    // |4 -2  5|
    // |2  8  7|  det = -306
    float mat3x3[9] = {6, 1, 1, 4, -2, 5, 2, 8, 7};
    float det3;
    MatrixDet3x3(mat3x3, &det3);
    printf("Det(3x3) = %.1f\n", det3);

    // ===== 測試 Adj(3x3) =====
    float adj[9];
    MatrixAdjoint3x3(mat3x3, adj);
    printf("Adj(3x3) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.1f\t", adj[r * 3 + c]);
        }
        printf("\n");
    }

    // ===== 測試 Inv(3x3) =====
    float inv[9];
    MatrixInverse3x3(mat3x3, inv);
    printf("Inv(3x3) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.4f\t", inv[r * 3 + c]);
        }
        printf("\n");
    }

    // ===== 驗證: A * Inv = I =====
    float check[9];
    // 手動計算 3x3 乘法
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            check[r * 3 + c] = 0;
            for (int k = 0; k < 3; k++) {
                check[r * 3 + c] += mat3x3[r * 3 + k] * inv[k * 3 + c];
            }
        }
    }
    printf("A * A^(-1) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.4f\t", check[r * 3 + c]);
        }
        printf("\n");
    }

    // ===== 測試 PInv(3x3)（非奇異時 PInv = Inv）=====
    float pinv[9];
    MatrixPseudoInverse3x3(mat3x3, pinv);
    printf("PInv(3x3) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.4f\t", pinv[r * 3 + c]);
        }
        printf("\n");
    }

    // 驗證: A * PInv = I（重用矩陣乘法）
    float pcheck[9];
    MatrixMultiplication(mat3x3, pinv, pcheck, 3, 3, 3);
    printf("A * PInv =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.4f\t", pcheck[r * 3 + c]);
        }
        printf("\n");
    }

    // ===== 測試 PInv(3x3)（奇異矩陣：應印出警告）=====
    float singular[9] = {1, 2, 3, 2, 4, 6, 1, 1, 1}; // 第一列 = 第二列 - ...，det = 0
    float pinv_s[9];
    MatrixPseudoInverse3x3(singular, pinv_s);

    return 0;
}
