#ifndef MATRIXOP_H
#define MATRIXOP_H

/**
 * 矩陣轉置
 * @param matrixA 輸入矩陣 (rows x cols)
 * @param matrixB 輸出矩陣 (cols x rows)
 * @param rows    輸入矩陣的行數
 * @param cols    輸入矩陣的列數
 */
void MatrixTranspose(const float* matrixA, float* matrixB, int rows, int cols);
void MatrixAddition(float* matrixA, float* matrixB, float* result, int rows, int cols);
void MatrixMultiplication(float* matrixA, float* matrixB, float* result);
void MatrixElementWiseMultiplication(float* matrixA, float* matrixB, float* result);
void MatrixDet2x2(float* matrixA, float* result);
void MatrixDet3x3(float* matrixA, float* result);
void MatrixAdjoint3x3(float* matrixA, float* result);
void MatrixPseudoInverse3x3(float* matrixA, float* result);

#endif // MATRIXOP_H