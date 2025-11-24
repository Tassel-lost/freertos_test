//
// Created by 流苏 on 2025/11/4.
//
#include "usart.h"
#include "remote_control.h"
#include "cmsis_os2.h"
#include"can.h"
#include "GM6020.h"
uint16_t size_test;
extern uint8_t rx_buf[32];
extern RC rc;
extern osSemaphoreAttr_t test_semaphore_attributes  ;
extern osSemaphoreId_t test_semaphore_handle;
extern CAN_TxHeaderTypeDef tx_header;
extern CAN_RxHeaderTypeDef rx_header;

uint8_t tx_data[8]={0};
uint8_t rx_data[8]={0};
PID spid(0.004f, 0.0f, 0.f, 0.4, 3, 0.1f);
PID ppid(60.0f, 500.0f, 50.0f, 0, 3000, 0.1f);


PID spid_1 (0.001f, 0.0f, 0.f, 0.4, 3, 0.1f);
PID ppid_1 (110.0f, 0.01f, 2000.0f, 50, 3000, 0.1f);
GM6020 motor_0(1.0f, spid, ppid, 0, 0,-19.9+10.76,-180.f,180.f,0);//水平
GM6020 motor_1(1.0f, spid_1, ppid_1, 0, 0,19.25+66.36-62-0.6,-28.f,20.f,1);//垂直
extern"C" void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef*huart,uint16_t size) {
    if (huart==&huart3) {
        size_test=size;
        if (size==18) {
            //rc.handle();
            osSemaphoreRelease(test_semaphore_handle);
        }
        HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rx_buf,32);
    }
}
extern "C" void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef* hcan) {
    if (hcan==&hcan1) {
        HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rx_header, rx_data);
        if (rx_header.StdId==0x205) {
            motor_0.canRxMsgCallback(rx_data);
        }
        else if (rx_header.StdId==0x208) {
            motor_1.canRxMsgCallback(rx_data);

        }
    }
}
//HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rx_buf,32);