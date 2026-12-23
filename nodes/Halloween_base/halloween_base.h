
#ifndef HALLOWEEN_BASE_H
#define HALLOWEEN_BASE_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <ArduinoOTA.h>
#include ""

#define LED_PIN D4

extern WiFiClient wifiClient;
extern PubSubClient mqttClient;
extern uint8_t connection_retries;
extern char base_topic[32];
extern char node_topic[32];
extern char node_id[32];

extern unsigned long current_millis;

// Connection variables, timers and constants
extern unsigned long connection_check_timer;
const unsigned long CONNECTION_CHECK_PERIOD = 1000UL * 60 * 1; // 1 minute

extern uint8_t remote_enabled;
extern char cmd;
extern uint8_t indicator_state;
extern uint8_t stealth;

void callback(const MQTT::Publish& pub);
void halloween_setup(char* name);
void halloween_loop();
void set_indicator_on();
void set_indicator_off();

void ArduinoOTA_setup();
void OTA_onStart();

void case_number(uint8_t nbr=255);
void case_o();
void case_k();
void case_default(uint8_t nbr);

#endif
