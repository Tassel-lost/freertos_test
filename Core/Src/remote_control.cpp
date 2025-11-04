//
// Created by 流苏 on 2025/10/25.
//
#include "usart.h"
#include "remote_control.h"
#include <cstring>
#include <iterator>
extern uint8_t rx_buf[32];
void RC::init() {
    __HAL_UART_CLEAR_IDLEFLAG(&huart3);
    __HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, rx_buf, 32);

}
void RC::handle() {
    memcpy(rx_data,rx_buf,18);
 right_bar_horizontal    = (float)((int16_t)(((uint16_t)rx_data[0] | ((uint16_t)rx_data[1] << 8)) & 0x07FF) - 1024) / 660.f;
  right_bar_vertical   = (float)((int16_t)((((uint16_t)rx_data[1] >> 3) | ((uint16_t)rx_data[2] << 5)) & 0x07FF) - 1024) / 660.f;
   left_bar_horizontal   = (float)((int16_t)((((uint16_t)rx_data[2] >> 6) | ((uint16_t)rx_data[3] << 2) | ((uint16_t)rx_data[4] << 10)) & 0x07FF) - 1024) / 660.f;
  left_bar_vertical  = (float)((int16_t)((((uint16_t)rx_data[4] >> 1) | ((uint16_t)rx_data[5] << 7)) & 0x07FF) - 1024) / 660.f;
    switch((rx_data[5] >> 4) & 0x03 ) {
        case 1:right_switch=UP;break;
            case 3:right_switch=MID;break;
            case 2:right_switch=DOWN;break;
            default:right_switch=UP;break;
    }
    switch((rx_data[5] >> 6) & 0x03 ) {
        case 1:left_switch=UP;break;
            case 3:left_switch=MID;break;
            case 2:left_switch=DOWN;break;
            default:left_switch=UP;break;
    }
}
