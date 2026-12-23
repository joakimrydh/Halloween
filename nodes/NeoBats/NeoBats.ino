
#include "src/eyes.h"
#define BRIGHTNESS 100

#include <halloween_base.h>

byte active_color = 0;
byte _active_color = 255; // Set last active color different from active color to trigger a message
unsigned long active_timer;
const unsigned long ACTIVE_PERIOD = 1000UL * 30;

const byte NUM_COLORS = 2;
const uint32_t colors[NUM_COLORS] = {
    strip.Color(50, 0, 0, 0),
    strip.Color(255, 0, 0, 0),
};

const uint8_t EYES_COUNT = 21;
eyes* eyes_array[EYES_COUNT];

void setup() {
    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.clear();
    strip.show();

    halloween_setup("eyes2");

    for (uint8_t i=0;i<EYES_COUNT;i++) {
        eyes_array[i] = new eyes(i);
    }
    uint8_t initial = 0;
    initial += random(5);
    eyes_array[initial]->wakeup();
    initial += random(1, 5);
    eyes_array[initial]->wakeup();
    initial += random(1, 5);
    eyes_array[initial]->wakeup();
    initial += random(1, 5);
    eyes_array[initial]->wakeup();
    initial += random(1, 5);
    eyes_array[initial]->wakeup();
}

void loop() {
    halloween_loop();

    bool updated = false;
    for (uint8_t i=0;i<EYES_COUNT;i++) {
        updated |= eyes_array[i]->update(current_millis, remote_enabled);
        if (eyes_array[i]->wake_someone()) {
            while (!eyes_array[random(EYES_COUNT)]->wakeup()) {}
        }
    }
    if (updated) strip.show();

    if (active_color && current_millis - active_timer >= ACTIVE_PERIOD) {
        active_color = 0;
        remote_enabled = 1;
    }

    if (_active_color != active_color) {
        _active_color = active_color;

        for (uint8_t i=0;i<EYES_COUNT;i++) {
            eyes_array[i]->set_color(colors[active_color]);
        }

        char buffer[4];
        itoa(active_color, buffer, 10);
        mqttClient.publish(MQTT::Publish(node_topic, buffer).set_retain(true));
    }

}

void case_number(uint8_t nbr) {
    Serial.print("case_number(");
    Serial.print(nbr);
    Serial.println(")");
    if (remote_enabled) {
        remote_enabled = 2;
        active_color = 1;
        Serial.print("active_color ");
        Serial.println(active_color);
        active_timer = current_millis;
    }
}

void case_o(){}
void case_k(){}
void case_default(uint8_t nbr){}

void OTA_onStart() {
    for (uint8_t i=0;i<EYES_COUNT;i++) {
        eyes_array[i]->sleep();
    }
    strip.show();
}
