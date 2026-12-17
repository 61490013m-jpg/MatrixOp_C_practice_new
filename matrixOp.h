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

#endif // MATRIXOP_H
