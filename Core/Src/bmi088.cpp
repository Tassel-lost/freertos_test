#include "bmi088.h"
#include "gpio.h"
uint8_t dummy=0;

void bmi088_write_byte(uint8_t tx_data) {
    HAL_SPI_Transmit(&hspi1, &tx_data, 1,10);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}
void bmi088_read_byte(uint8_t *rx_data, uint8_t length) {
    HAL_SPI_Receive(&hspi1, rx_data, length,10);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
}
void bmi088_write_reg(uint8_t reg, uint8_t data) {
    uint8_t low_data=reg & 0x7F;
    bmi088_write_byte(low_data);
    bmi088_write_byte(data);
}
void BMI088_ACCEL_NS_L(void) {
    HAL_GPIO_WritePin(CS1_Accel_GPIO_Port, CS1_Accel_Pin, GPIO_PIN_RESET);
}
void BMI088_ACCEL_NS_H(void) {
    HAL_GPIO_WritePin(CS1_Accel_GPIO_Port, CS1_Accel_Pin, GPIO_PIN_SET);
}
void BMI088_GYRO_NS_L(void) {
    HAL_GPIO_WritePin(CS1_Gyro_GPIO_Port,CS1_Gyro_Pin , GPIO_PIN_RESET);
}
void BMI088_GYRO_NS_H(void) {
    HAL_GPIO_WritePin(CS1_Gyro_GPIO_Port,CS1_Gyro_Pin , GPIO_PIN_SET);
}
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data) {
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();
    bmi088_write_reg(reg, data);
    BMI088_ACCEL_NS_H();
}
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) {
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();

    uint8_t low_data=reg | 0x80;
    bmi088_write_byte(low_data);
    bmi088_read_byte(&dummy,1);
    bmi088_read_byte(rx_data,length);

    BMI088_ACCEL_NS_H();
}
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data) {
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();
    bmi088_write_reg(reg, tx_data);
    BMI088_GYRO_NS_H();
}
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) {
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();

    uint8_t low_data=reg | 0x80;
    bmi088_write_byte(low_data);
    bmi088_read_byte(rx_data,length);

    BMI088_GYRO_NS_H();
}

IMU::IMU() : mahony_filter(0.01f, 2.0f, 0.5f){
    raw_range = 0;
    gyro_range = 0;
    acc_x = 0;
    acc_y = 0;
    acc_z = 0;
    gyro_x = 0;
    gyro_y = 0;
    gyro_z = 0;
    pitch = 0;
    roll = 0;
    yaw = 0;
    q[0]=1.0f;
    q[1]=0.0f;
    q[2]=0.0f;
    q[3]=0.0f;

    gyro_x_first=0.0f;
    gyro_y_first=0.0f;
    gyro_z_first=0.0f;
    counter=0;
}
void IMU::acc_calculate() {
    bmi088_accel_read_reg(0x41, &raw_range, 1);
    raw_range&=0x03;
    bmi088_accel_read_reg(0x12, accel_data, 6);
    int16_t acc_x_tmp=(accel_data[1]<<8 )| accel_data[0];
    int16_t acc_y_tmp=(accel_data[3]<<8 )| accel_data[2];
    int16_t acc_z_tmp=(accel_data[5]<<8 )| accel_data[4];
    float acc_x_g=(float)acc_x_tmp/1000.f;
    float acc_y_g=(float)acc_y_tmp/1000.f;
    float acc_z_g=(float)acc_z_tmp/1000.f;
    float ratio=0.0f;
    switch (raw_range) {
        case 0x00:ratio=0.09155f*9.8f;break;
        case 0x01:ratio=0.1831f*9.8f;break;
        case 0x02:ratio=0.36621f*9.8f;break;
        case 0x03:ratio=0.73242f*9.8f;break;
        default:ratio=0.0f;break;
    }
    acc_x=acc_x_g*ratio;
    acc_y=acc_y_g*ratio;
    acc_z=acc_z_g*ratio;
}
void IMU::gyro_calculate() {
    bmi088_gyro_read_reg(0x0F, &gyro_range, 1);
    gyro_range&=0x07;
    bmi088_gyro_read_reg(0x02, gyro_data, 6);
    int16_t gyro_x_tmp=(gyro_data[1]<<8 )| gyro_data[0];
    int16_t gyro_y_tmp=(gyro_data[3]<<8)| gyro_data[2];
    int16_t gyro_z_tmp=(gyro_data[5]<<8)| gyro_data[4];
    float ratio=0.0f;
    switch (gyro_range) {
        case 0x00:ratio=2000.f/32767.f/180.0f*3.1415926f;break;
        case 0x01:ratio=1000.f/32767.f/180.0f*3.1415926f;break;
        case 0x02:ratio=500.f/32767.f/180.0f*3.1415926f;break;
        case 0x03:ratio=250.f/32767.f/180.0f*3.1415926f;break;
        case 0x04:ratio=125.f/32767.f/180.0f*3.1415926f;break;
        default:ratio=0.0f;break;
    }
    gyro_x=(float)gyro_x_tmp*ratio;
    gyro_y=(float)gyro_y_tmp*ratio;
    gyro_z=(float)gyro_z_tmp*ratio;
}
void IMU::attitude_calculate() {
    float pitch_tmp;
    float roll_tmp;
    float yaw_tmp;

    float ws[3] = {gyro_x, gyro_y, gyro_z};  // 角速度 [rad/s]
    float as[3] = {acc_x, acc_y, acc_z};     // 加速度 [m/s²]
    // float ws[3] = {gyro_x, -gyro_z, gyro_y};  // X不变，Y和Z交换并翻转
    // float as[3] = {acc_x, -acc_z, acc_y};     // 同样的变换
    // 使用Mahony算法更新四元数
    mahony_filter.update(q, ws, as);

    // 从四元数解算欧拉角（弧度）
    // 从四元数解算欧拉角（弧度）
    // q[0]=w, q[1]=x, q[2]=y, q[3]=z
    float w = q[0], x = q[1], y = q[2], z = q[3];

    // 滚转角 (roll, φ) - X轴旋转
    float sinr_cosp = 2.0f * (w * x + y * z);
    float cosr_cosp = 1.0f - 2.0f * (x * x + y * y);
    roll_tmp = std::atan2(sinr_cosp, cosr_cosp);

    // 俯仰角 (pitch, θ) - Y轴旋转
    float sinp = 2.0f * (w * y - z * x);
    // 处理俯仰角奇异点（±90度）
    if (std::fabs(sinp) >= 1.0f) {
        pitch_tmp = std::copysign(3.14159f / 2.0f, sinp);  // 使用90度
    } else {
        pitch_tmp = std::asin(sinp);
    }

    // 偏航角 (yaw, ψ) - Z轴旋转
    float siny_cosp = 2.0f * (w * z + x * y);
    float cosy_cosp = 1.0f - 2.0f * (y * y + z * z);
    yaw_tmp = std::atan2(siny_cosp, cosy_cosp);
    pitch=pitch_tmp;
    roll=roll_tmp;
    yaw=yaw_tmp;
}

void IMU::bias_calculate() {
    acc_calculate();
    gyro_calculate();

    gyro_x_first+=gyro_x;
    gyro_y_first+=gyro_y;
    gyro_z_first+=gyro_z;
    counter++;
}

void IMU::bias_minor() {
    if (counter==0)counter=1;

    gyro_x=gyro_x-(gyro_x_first/counter);
    gyro_y=gyro_y-(gyro_y_first/counter);
    gyro_z=gyro_z-(gyro_z_first/counter);
}