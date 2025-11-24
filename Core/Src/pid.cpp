#include "pid.h"

// Created by 流苏 on 2025/10/18.
//
// 实现有参构造函数
float dout_without_filter = 0;
PID::PID(float kp, float ki, float kd, float i_max, float out_max, float d_filter_k):
    kp_(kp),
    ki_(ki),
    kd_(kd),
    i_max_(i_max),
    out_max_(out_max),
    d_filter_k_(d_filter_k) {
    reset();
}
void PID::reset(void) {
    ref_ = 0.0;
    fdb_ = 0.0;
    err_ = 0.0;
    err_sum_ = 0.0;
    last_err_ = 0.0;
    pout_ = 0.0;
    iout_ = 0.0;
    dout_ = 0.0;
    last_dout_ = 0.0;
}
float PID::calc(float ref, float fdb) {
    ref_ = ref;
    fdb_ = fdb;
    err_ = ref_ - fdb_;
    err_sum_ += err_;
    pout_ = err_ * kp_;
    iout_ = err_sum_ * ki_;
    if (iout_ > i_max_) {
        iout_ = i_max_;
        err_sum_ -=err_;
    } else if (iout_ < -i_max_) {
        iout_ = -i_max_;
        err_sum_ -=err_;
    }
    dout_without_filter = (err_ - last_err_);
    dout_ = dout_without_filter * d_filter_k_ * kd_ + last_dout_ * (1 - d_filter_k_);
    last_err_ = err_;
    last_dout_ = dout_;
    float out = pout_ + dout_ + iout_;
    if (out > out_max_) {
        out = out_max_;
    } else if (out < -out_max_) {
        out = -out_max_;
    }
    return out;
}