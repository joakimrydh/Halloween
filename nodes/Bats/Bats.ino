
#include "src/bat.h"

#include <halloween_base.h>

byte active = 0;
byte _active = 255; // Set last active state different from active to trigger a message
unsigned long active_timer;
const unsigned long ACTIVE_PERIOD = 1000UL * 20;

bat Bat = bat();

void setup() {
    stealth = 255; // Bats are always in stealth. Oooh...
    halloween_setup("bat1");
}

void loop() {
    halloween_loop();
    Bat.update(current_millis, remote_enabled);

    if (active && current_millis - active_timer >= ACTIVE_PERIOD) {
        active = 0;
        remote_enabled = 1;
    }

    if (_active != active) {
        _active = active;

        char buffer[4];
        itoa(active, buffer, 10);
        mqttClient.publish(MQTT::Publish(node_topic, buffer).set_retain(true));
    }

}

void case_number(uint8_t nbr) {
    Serial.print("case_number(");
    Serial.print(nbr);
    Serial.println(")");
    if (remote_enabled) {
        remote_enabled = 2;
        active = 1;
        Serial.print("active ");
        Serial.println(active);
        active_timer = current_millis;
    }
}

void case_o(){}
void case_k(){}
void case_default(uint8_t nbr){}

void OTA_onStart() {
    Bat.sleep();
}
