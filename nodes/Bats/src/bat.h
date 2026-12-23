
#ifndef BAT_H
#define BAT_H
#include <Arduino.h>

#define LED_PIN D3

const unsigned long ON_PERIOD = 1000UL * 5;
const unsigned long OFF_PERIOD = 150UL;

class bat{
    private:
        uint8_t double_blink_chance;
        bool on;
        unsigned long blink_timer;
        unsigned long current_period;

    public:
        bat();
        bool update(unsigned long now, uint8_t mode);
        void sleep();
};

#endif
