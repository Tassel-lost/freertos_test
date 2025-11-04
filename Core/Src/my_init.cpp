//
// Created by 流苏 on 2025/11/4.
//
#include "bmi088.h"
#include "usart.h"
#include "my_init.h"
extern uint8_t rx_buf[32];
IMU imu;
RC rc;
void bmi088_init(void) {
    // Soft Reset ACCEL
    BMI088_ACCEL_NS_L();
    bmi088_write_reg(0x7E, 0xB6); // Write 0xB6 to ACC_SOFTRESET(0x7E)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();

    // Soft Reset GYRO
    BMI088_GYRO_NS_L();
    bmi088_write_reg(0x14, 0xB6); // Write 0xB6 to GYRO_SOFTRESET(0x14)
    HAL_Delay(30);
    BMI088_GYRO_NS_H();

    // Switch ACCEL to Normal Mode
    BMI088_ACCEL_NS_L();
    HAL_Delay(1);
    bmi088_write_reg(0x7D, 0x04); // Write 0x04 to ACC_PWR_CTRL(0x7D)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();
}
void usart_my_init(void) {
    //rc.init();
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rx_buf,32);
}