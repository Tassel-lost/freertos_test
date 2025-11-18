//
// Created by 流苏 on 2025/10/25.
//

#ifndef SPI_TEST_REMOTE_CONTROL_H
#define SPI_TEST_REMOTE_CONTROL_H

#include "main.h"

class RC {
    private:

    uint8_t rx_data[18];
    bool is_linking=false;
    float left_bar_horizontal=0.0f;
    float left_bar_vertical=0.0f;
    float right_bar_horizontal=0.0f;
    float right_bar_vertical=0.0f;
    enum sw {UP,MID,DOWN};
    sw left_switch=MID;
    sw right_switch=MID;
    public:
    bool is_linked(){return is_linking;}
    void detect_linking(bool islink){is_linking=islink;}
    void init();
    void handle();
    float control_left(){return left_bar_horizontal*175.0f;}
    float control_right(){float tmp= right_bar_horizontal*20.0f;
        if (tmp>18.0){tmp=18.0;}
        return tmp;}
    bool is_enabled() {
        if (left_switch==DOWN)
            {return false;}
        else {return true;}
    }
};



#endif //SPI_TEST_REMOTE_CONTROL_H