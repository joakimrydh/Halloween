
#define PIR_PIN D2

#include <halloween_base.h>

unsigned long active_timer = 1; // Delays arm for ACTIVE_PERIOD at startup
const unsigned long ACTIVE_PERIOD = 1000UL * 60;

void setup () {
    halloween_setup("trigger2");

    pinMode(PIR_PIN, INPUT_PULLUP);
    digitalWrite(LED_PIN, HIGH);
}

void loop () {
    halloween_loop();

    if (digitalRead(PIR_PIN) && active_timer == 0) {
        set_indicator_off(); // digitalWrite(LED_PIN, HIGH);
        active_timer = current_millis;
        Serial.println("Trigger");
        mqttClient.publish(MQTT::Publish(base_topic, "r").set_retain(false)); // Trigger other nodes
        // mqttClient.publish(MQTT::Publish(base_topic, "6").set_retain(false)); // Trigger other nodes
        mqttClient.publish(MQTT::Publish(node_topic, "1").set_retain(false)); // Log state
    }

    if (active_timer && current_millis - active_timer >= ACTIVE_PERIOD) {
        set_indicator_on(); // if (remote_enabled) digitalWrite(LED_PIN, LOW);
        active_timer = 0;
        Serial.println("Armed");
        mqttClient.publish(MQTT::Publish(node_topic, "0").set_retain(true));
    }
}

void case_number(uint8_t nbr) {}

void case_o(){
    active_timer = 0; // Enables triggering immediately
}
void case_k(){}
void case_default(uint8_t nbr){}

void OTA_onStart() {}
