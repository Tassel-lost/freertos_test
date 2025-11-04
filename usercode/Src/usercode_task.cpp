//
// Created by 流苏 on 2025/11/1.
//
#include "usercode_task.h"
#include "cmsis_os2.h"

uint32_t count=0;
uint32_t recv=0;
uint32_t send=0;
uint32_t recv2=0;


osMessageQueueAttr_t test_queue_attributes = {.name="queue"};
osMessageQueueId_t test_queue_handle;

osSemaphoreAttr_t test_semaphore_attributes = { .name = "test_semaphore" };
osSemaphoreId_t test_semaphore_handle;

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
[[noreturn]] void usercode_task3(void *argument) {
    while (true) {
        const auto tick = osKernelGetTickCount();
        if (send++ % 5 == 0) {
            osSemaphoreRelease(test_semaphore_handle);
        }
        osDelayUntil(tick + 1);
    }
}

[[noreturn]] void usercode_task4(void *argument) {
        while (true) {
        osSemaphoreAcquire(test_semaphore_handle, osWaitForever);
        recv2++;
    }
}


osThreadId_t usercode_task_handle;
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
    test_semaphore_handle = osSemaphoreNew(1, 0, &test_semaphore_attributes);
    test_queue_handle=osMessageQueueNew(10,sizeof(uint32_t),&test_queue_attributes);
    usercode_task_handle=osThreadNew(usercode_task, NULL, &usercode_task_attributes);
    usercode_task2_handle = osThreadNew(usercode_task2, NULL, &usercode_task2_attributes);
    usercode_task3_handle = osThreadNew(usercode_task3, NULL, &usercode_task3_attributes);
    usercode_task4_handle = osThreadNew(usercode_task4, NULL, &usercode_task4_attributes);
}


// test_queue_handle=osMessageQueueNew()