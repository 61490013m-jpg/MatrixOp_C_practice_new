#ifndef MATRIXOP_H
#define MATRIXOP_H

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

#endif // MATRIXOP_H
