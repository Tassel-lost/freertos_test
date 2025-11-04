//
// Created by 流苏 on 2025/11/4.
//
#include "usart.h"
#include "remote_control.h"
#include "cmsis_os2.h"
uint16_t size_test;
extern uint8_t rx_buf[32];
extern RC rc;
extern osSemaphoreAttr_t test_semaphore_attributes  ;
extern osSemaphoreId_t test_semaphore_handle;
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

//HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rx_buf,32);