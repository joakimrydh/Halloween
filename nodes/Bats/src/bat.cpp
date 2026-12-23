

#include "bat.h"

bat::bat() {
    double_blink_chance = random(5, 20);
    on = false;
    analogWriteRange(255); // Use a uint8_t as analog range. Standard is 1023 and that many levels are not needed.
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    blink_timer = 0;
    current_period = ON_PERIOD*random(5);
}
bool bat::update(unsigned long now, uint8_t mode) {
    if (now - blink_timer >= current_period) {
        blink_timer = now;
        if (on) {
            digitalWrite(LED_PIN, LOW);
            current_period = OFF_PERIOD;
        } else {
            uint8_t level = 0;
            if (mode == 2) {
                level = 255;
            } else if (mode == 1) {
                level = 50;
            }
            analogWrite(LED_PIN, level);

            // Double blink some % of the time.
            if (random(100) < double_blink_chance) {
                current_period = OFF_PERIOD;
            } else {
                current_period = ON_PERIOD + random(0,2000); // Randomize on-period
            }

            // If mode is 2, times are cut in half.
            if (mode == 2) current_period = current_period>>1;
        }
        on = !on;
        return true;
    }
    return false;
}

void bat::sleep() {
    digitalWrite(LED_PIN, LOW);
}
