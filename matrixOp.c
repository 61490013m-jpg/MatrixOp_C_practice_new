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
    // Implementation for 3x3 determinant
}

void MatrixAdjoint3x3(float* matrixA, float* result) {
    // Implementation for 3x3 adjoint
}

void MatrixPseudoInverse3x3(float* matrixA, float* result) {
    // Implementation for 3x3 pseudo-inverse
}

int main(void) {
    // 測試 Det(2x2)
    // |3  8|
    // |4  6|  det = 3*6 - 8*4 = 18 - 32 = -14
    float mat2x2[4] = {3, 8, 4, 6};
    float det2;
    MatrixDet2x2(mat2x2, &det2);
    printf("Det(2x2) of [3 8; 4 6] = %.1f\n", det2);

    return 0;
}