

#include "eyes.h"

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRBW + NEO_KHZ800);

eyes::eyes(uint8_t i) {
    index = (i*7)+1;
    double_blink_chance = random(5, 20);
    move_chance = random(1, 10);
    moved = random(-1, 2);
    did_move = false;
    on = false;
    awake = 0;//random(0, 15) >= 3; // Quite a lot of eyes should not be awake. Sleeping eyes are still active, but are not drawn.
    blink_timer = 0;
    current_period = ON_PERIOD*random(5);
    variation = 0;//random(0,2000);
}

bool eyes::update(unsigned long now, uint8_t mode) {
    if (now - blink_timer >= current_period) {
        blink_timer = now;
        if (on) {
            strip.setPixelColor(index+moved, 0);
            strip.setPixelColor(index+1+moved, 0);
            current_period = OFF_PERIOD;
            // Move left/right some % of the time
            if (random(100) < move_chance) {
                did_move = true;
                if (moved != 0) {
                    moved = 0;
                } else {
                    moved = random(-1, 2); // random number, [-1,0,1]
                }
                // Longer blink when we moved.
                current_period += 4*OFF_PERIOD;
            }
        } else {
            uint32_t current_color = 0;
            // If mode is 2, the color should be shown.
            // If mode is 1, the color should be shown, if we are awake.
            if (mode == 2) {
                current_color = color;
            }
            if (mode == 1 && awake) {
                current_color = color;
            }
            strip.setPixelColor(index+moved, current_color);
            strip.setPixelColor(index+1+moved, current_color);

            // Randomize on period
            variation = random(0,2000);
            current_period = ON_PERIOD + variation;
            // If we did not move, double blink some % of the time.
            if (!did_move && random(100) < double_blink_chance) {
                current_period = OFF_PERIOD;
            }
            did_move = false;
            // If mode is 2, times are cut in half.
            if (mode == 2) current_period = current_period>>1;
        }
        on = !on;
        if (awake) awake--; // decrease the time remaining until it is time to sleep.
        return true;
    }
    return false;
}

void eyes::set_color(uint32_t color) {
    this->color = color;
}

void eyes::sleep() {
    strip.setPixelColor(index+moved, 0);
    strip.setPixelColor(index+1+moved, 0);
}

// wakes this pair of eyes a random number of cycles.
bool eyes::wakeup() {
    if (awake > 1) {
        Serial.print(index);
        Serial.println(" is awake");
        return false;
    } else {
        Serial.print(index);
        Serial.println(" is up!");
        awake = random(10, 50);
        return true;
    }
}

// Returns true when it is time to wake another pair of eyes.
bool eyes::wake_someone() {
    if (awake == 1) {
        awake = 0;
        Serial.print(index);
        Serial.println(" wants to wake someone");
        return true;
    }
    return false;
}
