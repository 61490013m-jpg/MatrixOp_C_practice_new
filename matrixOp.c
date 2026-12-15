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
    // Implementation for 3x3 adjoint
}

void MatrixPseudoInverse3x3(float* matrixA, float* result) {
    // Implementation for 3x3 pseudo-inverse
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
    // |2  8  7|  det = 6*(-2*7 - 5*8) - 1*(4*7 - 5*2) + 1*(4*8 - (-2)*2)
    //           = 6*(-14-40) - 1*(28-10) + 1*(32+4) = -324 - 18 + 36 = -306
    float mat3x3[9] = {6, 1, 1, 4, -2, 5, 2, 8, 7};
    float det3;
    MatrixDet3x3(mat3x3, &det3);
    printf("Det(3x3) = %.1f\n", det3);

    return 0;
}