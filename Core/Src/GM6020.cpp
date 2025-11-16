//
// Created by 流苏 on 2025/10/3.
//


#include <math.h>
#include "GM6020.h"
extern uint8_t tx_data[8];
void GM6020::canRxMsgCallback(const uint8_t rx_data[8]) {
    int ecd_angle_origin = rx_data[0] << 8 | rx_data[1];
    ecd_angle_ = static_cast<float>(ecd_angle_origin) * 360.f / 8191.f -first_ecd_angle_;
    delta_ecd_angle_ = ecd_angle_ - last_ecd_angle_;
    last_ecd_angle_ = ecd_angle_;
    // if (delta_ecd_angle_ > 180.f) {
    //     delta_ecd_angle_ = 360.f - delta_ecd_angle_;
    // } else if (delta_ecd_angle_ < -180.f) {
    //     delta_ecd_angle_ = 360.f + delta_ecd_angle_;
    // }
    delta_angle_ = delta_ecd_angle_ / ratio_;
    angle_ += delta_angle_;
    if (angle_ < -180.f) {
        angle_ += 360.f;
    } else if (angle_ > 180.f) {
        angle_ -= 360.f;
    }
    int16_t current_origin = (rx_data[4] << 8 | rx_data[5]) & 0x3FFF;
    // if ((rx_data[4] & 0x80) != 0) {
    //     current_origin = current_origin * (-1);
    // }
    current_ = static_cast<float>(current_origin) * 3.0f / 16384.f;
    temp_ = rx_data[6];
    rotate_speed_ = (float)((int16_t)(rx_data[2] << 8 | rx_data[3])) / ratio_ * 6.0f;
}
void GM6020::SetPosition(float target_position, float feedforward_speed, float feedforward_intensity) {
    target_angle_ = target_position;
    if (target_angle_<max_target_angle_low_)target_angle_=max_target_angle_low_;
    else if (target_angle_>max_target_angle_high_)target_angle_=max_target_angle_high_;
    feedforward_speed_ = feedforward_speed;
    feedforward_intensity_ = feedforward_intensity;
    control_method_ = POSITION_SPEED;
}

void GM6020::SetSpeed(float target_speed, float feedforward_intensity) {
    target_speed_ = target_speed;
    feedforward_intensity_ = feedforward_intensity;
    control_method_ = SPEED;
}

void GM6020::SetIntensity(float intensity) {
    output_intensity_ = intensity;
    control_method_ = TORQUE;
}
void GM6020::handle() {
    switch (control_method_) {
        case TORQUE:
            break;

        case SPEED:
            fdb_speed_ = rotate_speed_;
            output_intensity_ = spid_.calc(target_speed_, fdb_speed_) + feedforward_intensity_;
            break;
        case POSITION_SPEED:
            fdb_angle_ = angle_;
            target_speed_ = ppid_.calc(target_angle_, fdb_angle_) + feedforward_speed_;
            fdb_speed_ = rotate_speed_;
            output_intensity_ = spid_.calc(target_speed_, fdb_speed_) + feedforward_intensity_;
            break;
    }
    int16_t current_tmp = (int16_t)(output_intensity_ * 16384.f / 3.0f);
    // tx_data[2] = current_tmp >> 8;
    // tx_data[3] = current_tmp | 0x0F;
    if (tag_==0) {
        tx_data[0] = current_tmp >> 8;
        tx_data[1] = current_tmp | 0x0F;
    }
    else if (tag_==1) {
        tx_data[6] = current_tmp >> 8;
        tx_data[7] = current_tmp | 0x0F;
    }
}
float GM6020::FeedforwardIntensityCalc(float current_angle) {
    float feedforward_torque = 0.5f * 9.8f * sinf(current_angle * 3.1415f / 180.f) * 55.24f / 1000.0f;
    float feedforward_curr = 0.0f;
    if (fabsf(feedforward_torque) <= 1.0f) {
        feedforward_curr = fabsf(feedforward_torque) * 2.1f + 0.4f;
    } else if (fabsf(feedforward_torque) <= 2.0f) {
        feedforward_curr = fabsf(feedforward_torque) * 2.5f;
    } else {
        feedforward_curr = fabsf(feedforward_torque) * 3.0f - 1.0f;
    }

    if (feedforward_torque < 0) {
        feedforward_curr *= -1;
    }
    //output_intensity_ = feedforward_curr;
    return feedforward_curr * 0.7f;
    // (4,11)(3,8)(2,5)(1,2.5)
}
float GM6020::curr_angle() {
    return angle_;
}
void GM6020::reset_i() {
    spid_.reset();
    ppid_.reset();
}