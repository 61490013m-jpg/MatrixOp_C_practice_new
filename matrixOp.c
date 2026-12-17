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