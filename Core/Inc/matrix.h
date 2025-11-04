//
// Created by 流苏 on 2025/11/6.
//

#ifndef FREERTOS_PROJECT_MATRIX_H
#define FREERTOS_PROJECT_MATRIX_H
#ifndef MATRIX_H
#define MATRIX_H

#include <cmath>

// 3维浮点向量
typedef float Vector3f[3];
// 4维浮点向量
typedef float Vector4f[4];
// 3x3浮点矩阵
typedef float Matrix33f[3][3];

// 矩阵运算函数声明
void Matrix33fTrans(const Matrix33f R, Matrix33f RT);
void Matrix33fMultVector3f(const Matrix33f R, const Vector3f v, Vector3f result);
void Vector3fCross(const Vector3f a, const Vector3f b, Vector3f result);
void Vector3fAdd(const Vector3f a, const Vector3f b, Vector3f result);
void Vector3fSub(const Vector3f a, const Vector3f b, Vector3f result);
float Vector3fNorm(const Vector3f v);
void Vector4fUnit(const Vector4f v, Vector4f result);

#endif // MATRIX_H
#endif //FREERTOS_PROJECT_MATRIX_H