//
// Created by 流苏 on 2025/10/12.
//

#ifndef SPI_TEST_BMI088_H
#define SPI_TEST_BMI088_H
#include "spi.h"
#include "mahony.h"
#include <math.h>
#ifdef __cplusplus
extern "C" {
#endif
void bmi088_write_byte(uint8_t tx_data);
void bmi088_read_byte(uint8_t *rx_data, uint8_t length);
void bmi088_write_reg(uint8_t reg, uint8_t data);
void BMI088_ACCEL_NS_L(void) ;
void BMI088_ACCEL_NS_H(void);
void BMI088_GYRO_NS_L(void);
void BMI088_GYRO_NS_H(void);
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data);
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length); // 加速度计读取，注意需要忽略第一位数据dummy byte
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);// 陀螺仪读取
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data); // gyro写入

#ifdef __cplusplus
}
#endif

class IMU {
private:
    uint8_t raw_range;
    uint8_t gyro_range;
    uint8_t accel_data[6]={0};
    uint8_t gyro_data[6]={0};
    float acc_x;
    float acc_y;
    float acc_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float pitch;
    float roll;
    float yaw;

    float gyro_x_first;
    float gyro_y_first;
    float gyro_z_first;
    uint16_t counter;
    Mahony mahony_filter;
    float q[4];  // 当前四元数 [w, x, y, z]
public:
    float get_pitch() { return pitch *180.0f / 3.14159f; }  // 返回角度制
    float get_roll() { return roll * 180.0f / 3.14159f; }    // 返回角度制
    float get_yaw() { return yaw * 180.0f / 3.14159f; }      // 返回角度制
    void acc_calculate();
    void gyro_calculate();
    void attitude_calculate();
    void bias_calculate();
    void bias_minor();
    IMU();
};


#endif //SPI_TEST_BMI088_H