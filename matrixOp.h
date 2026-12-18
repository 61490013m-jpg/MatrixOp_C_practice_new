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

/**
 * 矩陣乘法
 * @param matrixA 第一個矩陣 (m x n)
 * @param matrixB 第二個矩陣 (n x p)
 * @param result  結果矩陣 (m x p)
 * @param m       A 的行數
 * @param n       A 的列數 = B 的行數
 * @param p       B 的列數
 */
void MatrixMultiplication(const float* matrixA, const float* matrixB, float* result, int m, int n, int p);

/**
 * 矩陣元素相乘（逐元素相乘）
 * @param matrixA 第一個矩陣 (rows x cols)
 * @param matrixB 第二個矩陣 (rows x cols)
 * @param result  結果矩陣 (rows x cols)
 * @param rows    行數
 * @param cols    列數
 */
void MatrixElementWiseMultiplication(const float* matrixA, const float* matrixB, float* result, int rows, int cols);
void MatrixDet2x2(float* matrixA, float* result);
void MatrixDet3x3(float* matrixA, float* result);
void MatrixAdjoint3x3(float* matrixA, float* result);
void MatrixInverse3x3(float* matrixA, float* result);
void MatrixPseudoInverse3x3(float* matrixA, float* result);

#endif // MATRIXOP_H
