//
// Created by 流苏 on 2025/11/1.
//
#include "usercode_task.h"
#include "cmsis_os2.h"

uint32_t count=0;
uint32_t recv=0;

osThreadId_t usercode_task_handle;
osMessageQueueAttr_t test_queue_attributes = {.name="queue"};
osMessageQueueId_t test_queue_handle;
[[noreturn]] void usercode_task(void *pvParameters) {
    while (1) {
        const auto tick = osKernelGetTickCount();
        ++count;
        osMessageQueuePut(test_queue_handle, &count, 0, 0);
        osDelayUntil(tick+1);
    }
}
[[noreturn]] void usercode_task2(void *argument) {
    while (1) {
        osMessageQueueGet(test_queue_handle, &recv, nullptr,osWaitForever);
    }
}
constexpr osThreadAttr_t usercode_task_attributes = {
    .name="usercode_task",
    .stack_size=128*4,
    .priority=(osPriorityNormal),
};

osThreadId_t usercode_task2_handle;
constexpr osThreadAttr_t usercode_task2_attributes = {
    .name = "usercode_task2",
    .stack_size = 128 * 4,
    .priority = osPriorityNormal,
};

void usercode_task_init() {

    test_queue_handle=osMessageQueueNew(10,sizeof(uint32_t),&test_queue_attributes);
    usercode_task_handle=osThreadNew(usercode_task, NULL, &usercode_task_attributes);
    usercode_task2_handle = osThreadNew(usercode_task2, NULL, &usercode_task2_attributes);
}


// test_queue_handle=osMessageQueueNew()