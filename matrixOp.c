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

void MatrixMultiplication(float* matrixA, float* matrixB, float* result) {
    // Implementation for matrix multiplication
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
    // Implementation for 2x2 determinant
}

void MatrixDet3x3(float* matrixA, float* result) {
    // Implementation for 3x3 determinant
}

void MatrixAdjoint3x3(float* matrixA, float* result) {
    // Implementation for 3x3 adjoint
}

void MatrixPseudoInverse3x3(float* matrixA, float* result) {
    // Implementation for 3x3 pseudo-inverse
}

int main(void) {
    // 測試矩陣加法 (3x3)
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

    return 0;
}