
#ifndef EYES_H
#define EYES_H
#include <Adafruit_NeoPixel.h>

#define LED_PIN 4
#define LED_COUNT 150

extern Adafruit_NeoPixel strip;

const unsigned long ON_PERIOD = 1000UL * 5;
const unsigned long OFF_PERIOD = 150UL;

class eyes{
    private:
        uint8_t index;
        uint8_t double_blink_chance;
        uint8_t move_chance;
        int8_t moved;
        bool did_move;
        bool on;
        uint8_t awake;
        unsigned long blink_timer;
        unsigned long current_period;
        unsigned long variation;
        uint32_t color = strip.Color(255, 0, 0, 0);

    public:
        eyes(uint8_t i);
        bool update(unsigned long now, uint8_t mode);
        void set_color(uint32_t color);
        void sleep();
        bool wakeup();
        bool wake_someone();
};

#endif
