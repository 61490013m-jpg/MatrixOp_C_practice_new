#include <stdio.h>
#include "matrixOp.h"

void MatrixTranspose(float* matrixA, float* matrixB) {
    // Implementation for matrix transpose
}

void MatrixAddition(float* matrixA, float* matrixB, float* result) {
    // Implementation for matrix addition
}

void MatrixMultiplication(float* matrixA, float* matrixB, float* result) {
    // Implementation for matrix multiplication
}

void MatrixElementWiseMultiplication(float* matrixA, float* matrixB, float* result) {
    // Implementation for element-wise multiplication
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
    // Implementation for 3x3 pseudo-inverse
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
    // 測試 Det(2x2)
    float mat2x2[4] = {3, 8, 4, 6};
    float det2;
    MatrixDet2x2(mat2x2, &det2);
    printf("Det(2x2) of [3 8; 4 6] = %.1f\n", det2);

    // 測試 Det(3x3)
    // |6  1  1|
    // |4 -2  5|
    // |2  8  7|  det = -306
    float mat3x3[9] = {6, 1, 1, 4, -2, 5, 2, 8, 7};
    float det3;
    MatrixDet3x3(mat3x3, &det3);
    printf("Det(3x3) = %.1f\n", det3);

    // 測試 Adj(3x3)
    float adj[9];
    MatrixAdjoint3x3(mat3x3, adj);
    printf("Adj(3x3) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.1f\t", adj[r * 3 + c]);
        }
        printf("\n");
    }

    // 測試 Inv(3x3)
    float inv[9];
    MatrixInverse3x3(mat3x3, inv);
    printf("Inv(3x3) =\n");
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            printf("%.4f\t", inv[r * 3 + c]);
        }
        printf("\n");
    }

    // 驗證: A * Inv = I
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

    return 0;
}