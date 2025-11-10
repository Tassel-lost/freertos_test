//
// Created by 流苏 on 2025/10/3.
//

#ifndef freertos_project_GM6020_H
#define freertos_project_GM6020_H

#include "cstdint"
#include "pid.h"

class GM6020 {
private:
    const float ratio_; //电机减速比
    float angle_ = 0.0f;
    float delta_angle_ = 0.0f;
    float ecd_angle_ = 0.0f;
    float last_ecd_angle_ = 0.0f;
    float delta_ecd_angle_ = 0.0f;
    float rotate_speed_ = 0.0f;
    float current_ = 0.0f;
    float temp_ = 0.0f;
    PID spid_, ppid_;
    float target_angle_ = 0.0f;
    float fdb_angle_ = 0.0f;
    float target_speed_ = 0.0f;
    float fdb_speed_ = 0.0f;
    float feedforward_speed_ = 0.0f;
    float feedforward_intensity_ = 0.0f;
    float output_intensity_ = 0.0f;
    enum {
        TORQUE,
        SPEED,
        POSITION_SPEED,
    } control_method_;

public:
    explicit GM6020(
        const float ratio,
        const PID spid,
        const PID ppid,
        const float target_angle,
        const float target_speed
    ):
        ratio_(ratio),
        spid_(spid),
        ppid_(ppid),
        target_angle_(target_angle),
        target_speed_(target_speed) {};
    void canRxMsgCallback(const uint8_t rx_data[8]);
    void SetPosition(float target_position, float feedforward_speed, float feedforward_intensity);
    void SetSpeed(float target_speed, float feedforward_intensity);
    void SetIntensity(float intensity);
    void handle();
    void reset_i();
    // void SetFeedforward(float feedforward_speed, float feedforward_intensity);
    float FeedforwardIntensityCalc(float current_angle);
    float curr_angle();
};

#endif