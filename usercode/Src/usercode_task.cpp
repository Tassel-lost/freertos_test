//
// Created by 流苏 on 2025/11/1.
//
#include "usercode_task.h"
#include "cmsis_os2.h"
//#include "bmi088.h"
#include "my_init.h"
#include "usart.h"
#include "GM6020.h"
#include "can.h"
//#include "remote_control.h"
uint32_t count=0;
uint32_t recv=0;
uint32_t send=0;
uint32_t recv2=0;
uint32_t count1=0;
uint32_t count2=0;
uint8_t rx_buf[32]={0};
extern IMU imu;
extern RC rc;
extern CAN_TxHeaderTypeDef tx_header;
extern CAN_RxHeaderTypeDef rx_header;
extern uint8_t tx_data[8];
float roll=0.0f;
float pitch=0.0f;
float yaw=0.0f;
extern GM6020 motor_0;
extern GM6020 motor_1;
float target_position_0=0.f;
float target_position_1=0.f;
uint8_t zero_data[8]={0};
osMessageQueueAttr_t test_queue_attributes = {.name="queue"};
osMessageQueueId_t test_queue_handle;

osSemaphoreAttr_t test_semaphore_attributes = { .name = "test_semaphore" };
osSemaphoreId_t test_semaphore_handle;

// osEventFlagsAttr_t test_event_flags_attributes = { .name = "test_event_flags" };
// osEventFlagsId_t test_event_flags_handle;

float feedforward_cal(float target)
{
    // float target_gear[11]={-29.f,-25.95f,-20.5f,-15.5f,-9.75f,-4.87f,1.23f,7.08f,10.76f,17.76f,20.35f};
    // float forward_gear[11]={-0.176,-0.161,-0.18,-0.23,-0.29,-0.30,-0.37,-0.56,-0.78,-0.79,-0.82};
    // for (int i=1;i<11;i++) {
    //     if (target<target_gear[i]) {
    //         float feedforward=forward_gear[i-1]+(forward_gear[i]-forward_gear[i-1])*(target-target_gear[i-1])/(target_gear[i]-target_gear[i-1]);
    //         return feedforward*1;
    //     }
    // }
    // return forward_gear[10];
    return -0.5569*sinf(-0.029*target-2.081);
}


[[noreturn]] void IMU_CAL(void *pvParameters) {
    while (1) {
        const auto tick = osKernelGetTickCount();
        ++count;
        // osMessageQueuePut(test_queue_handle, &count, 0, 0);
        if (count<=1000) {
            //imu.bias_calculate();
            osDelayUntil(tick+1);
        }
        if (count>1000)
        {
            imu.acc_calculate();
            imu.gyro_calculate();
            imu.bias_minor();
            imu.attitude_calculate();
            pitch = imu.get_pitch();
            roll = imu.get_roll();
            yaw = imu.get_yaw();



            osDelayUntil(tick+10);
        }
    }
}
[[noreturn]] void RC_CAL(void *argument) {
    while (1) {
        osSemaphoreAcquire(test_semaphore_handle, osWaitForever);
        rc.handle();


    }
}


[[noreturn]] void usercode_task3(void *argument) {
    while (true) {
        const auto tick = osKernelGetTickCount();
        if (rc.is_enabled())
        {
            target_position_0 =rc.control_left();
            target_position_1 =rc.control_right();
            motor_0.SetPosition(target_position_0,0,0);
            motor_0.handle();
            motor_1.SetPosition(target_position_1,0,feedforward_cal(target_position_1));
            motor_1.handle();
            HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, CAN_FilterFIFO0);
        }
        else {
            HAL_CAN_AddTxMessage(&hcan1, &tx_header, zero_data, CAN_FilterFIFO0);
        }





        // motor_0.handle();

        osDelayUntil(tick + 1);
    }
}

[[noreturn]] void usercode_task4(void *argument) {
        while (true) {
        osSemaphoreAcquire(test_semaphore_handle, osWaitForever);
        recv2++;
    }
}


osThreadId_t IMU_CAL_handle;
constexpr osThreadAttr_t IMU_CAL_attributes = {
    .name="IMU_CAL_task",
    .stack_size=128*4,
    .priority=(osPriorityNormal),
};

osThreadId_t RC_CAL_handle;
constexpr osThreadAttr_t RC_CAL_attributes = {
    .name = "RC_CAL",
    .stack_size = 128 * 4,
    .priority = osPriorityNormal,
};

osThreadId_t usercode_task3_handle;
constexpr osThreadAttr_t usercode_task3_attributes = {
    .name = "usercode_task3",
    .stack_size = 128 * 4,
    .priority = osPriorityNormal,
};

osThreadId_t usercode_task4_handle;
constexpr osThreadAttr_t usercode_task4_attributes = {
    .name = "usercode_task4",
    .stack_size = 128 * 4,
    .priority = osPriorityNormal,
};

void usercode_task_init() {
    bmi088_init();
    test_semaphore_handle = osSemaphoreNew(1, 0, &test_semaphore_attributes);
    test_queue_handle=osMessageQueueNew(10,sizeof(uint32_t),&test_queue_attributes);
    IMU_CAL_handle=osThreadNew(IMU_CAL, NULL, &IMU_CAL_attributes);
    RC_CAL_handle = osThreadNew(RC_CAL, NULL, &RC_CAL_attributes);
    usart_my_init();
	
		//HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rx_buf,32);
    usercode_task3_handle = osThreadNew(usercode_task3, NULL, &usercode_task3_attributes);
    // usercode_task4_handle = osThreadNew(usercode_task4, NULL, &usercode_task4_attributes);
}


// test_queue_handle=osMessageQueueNew()