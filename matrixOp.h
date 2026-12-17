#ifndef MATRIXOP_H
#define MATRIXOP_H

/**
 * 矩陣元素相乘（逐元素相乘）
 * @param matrixA 第一個矩陣 (rows x cols)
 * @param matrixB 第二個矩陣 (rows x cols)
 * @param result  結果矩陣 (rows x cols)
 * @param rows    行數
 * @param cols    列數
 */
void MatrixElementWiseMultiplication(const float* matrixA, const float* matrixB, float* result, int rows, int cols);

#endif // MATRIXOP_H
