//
// Created by 流苏 on 2025/11/6.
//
#include "matrix.h"

/**
 * 3x3矩阵转置
 * @param R 输入矩阵
 * @param RT 转置后的输出矩阵
 */
void Matrix33fTrans(const Matrix33f R, Matrix33f RT) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            RT[j][i] = R[i][j];
        }
    }
}

/**
 * 3x3矩阵与3维向量相乘
 * @param R 输入矩阵
 * @param v 输入向量
 * @param result 结果向量
 */
void Matrix33fMultVector3f(const Matrix33f R, const Vector3f v, Vector3f result) {
    for (int i = 0; i < 3; i++) {
        result[i] = 0.0f;
        for (int j = 0; j < 3; j++) {
            result[i] += R[i][j] * v[j];
        }
    }
}

/**
 * 3维向量叉乘
 * @param a 第一个向量
 * @param b 第二个向量
 * @param result 叉乘结果
 */
void Vector3fCross(const Vector3f a, const Vector3f b, Vector3f result) {
    result[0] = a[1] * b[2] - a[2] * b[1];
    result[1] = a[2] * b[0] - a[0] * b[2];
    result[2] = a[0] * b[1] - a[1] * b[0];
}

/**
 * 3维向量加法
 * @param a 第一个向量
 * @param b 第二个向量
 * @param result 相加结果
 */
void Vector3fAdd(const Vector3f a, const Vector3f b, Vector3f result) {
    for (int i = 0; i < 3; i++) {
        result[i] = a[i] + b[i];
    }
}

/**
 * 3维向量减法
 * @param a 第一个向量
 * @param b 第二个向量
 * @param result 相减结果 (a - b)
 */
void Vector3fSub(const Vector3f a, const Vector3f b, Vector3f result) {
    for (int i = 0; i < 3; i++) {
        result[i] = a[i] - b[i];
    }
}

/**
 * 计算3维向量的范数（模长）
 * @param v 输入向量
 * @return 向量的模长
 */
float Vector3fNorm(const Vector3f v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/**
 * 4维向量单位化
 * @param v 输入向量
 * @param result 单位化后的输出向量
 */
void Vector4fUnit(const Vector4f v, Vector4f result) {
    float norm = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3]);

    if (norm > 1e-6f) {  // 避免除以零
        for (int i = 0; i < 4; i++) {
            result[i] = v[i] / norm;
        }
    } else {
        // 如果范数太小，保持原向量或设置为单位四元数
        result[0] = 1.0f;
        result[1] = 0.0f;
        result[2] = 0.0f;
        result[3] = 0.0f;
    }
}