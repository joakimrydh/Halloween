
#include "halloween_base.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient, MQTT_SERVER, MQTT_PORT);
uint8_t connection_retries = 50;
char base_topic[32] = "home/halloween/";
char node_topic[32] = "";
char node_id[32] = "Halloween";

unsigned long current_millis;

// Connection variables, timers and constants
unsigned long connection_check_timer;

uint8_t remote_enabled = 1;
char cmd = 0;
uint8_t indicator_state = 1;
uint8_t stealth = 0;

void callback(const MQTT::Publish& pub) {
    Serial.print("Received MQTT message: \"");Serial.print(pub.payload_string());
    Serial.print("\" on topic: ");Serial.println(pub.topic());

    // Extract the payload data and save in cmd. cmd is consumed in main loop.
    char _payload[2] = "";
    pub.payload_string().toCharArray(_payload, 2);
    cmd = _payload[0];
}

void halloween_setup(char* name) {
    Serial.begin(115200);
    Serial.println("");

    strcat(node_topic, base_topic);
    strcat(node_topic, name);
    Serial.print("node_topic ");
    Serial.println(node_topic);

    strcat(base_topic, "cmd");
    Serial.print("base_topic ");
    Serial.println(base_topic);

    name[0] = toupper(name[0]);
    strcat(node_id, name);
    Serial.print("node_id ");
    Serial.println(node_id);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    WiFi.mode(WIFI_STA);
    WiFi.hostname(node_id);
    WiFi.begin(WIFI_SSID, WIFI_PASS);

    while ((WiFi.status() != WL_CONNECTED) && connection_retries--) {
        digitalWrite(LED_PIN, HIGH);
        delay(250);
        digitalWrite(LED_PIN, LOW);
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("WiFi connected - IP: ");Serial.println(WiFi.localIP());
        delay(500);

        mqttClient.set_callback(callback);

        while (!mqttClient.connect(MQTT::Connect(node_id).set_keepalive(90).set_auth(MQTT_USER, MQTT_PASS)) && connection_retries--) {
            delay(1000);
        }

        if(mqttClient.connected()) {
            mqttClient.subscribe(base_topic);
            Serial.println("MQTT connected.");
            for(int i=0; i<10; i++)  {
                digitalWrite(LED_PIN, HIGH);
                delay(50);
                digitalWrite(LED_PIN, LOW);
                delay(50);
            }
        } else {
            Serial.print("Could not connect to MQTT server... restarting...");
            delay(1000);
            ESP.restart();
        }
    } else {
        Serial.print("Could not connect to WiFi... restarting...");
        delay(1000);
        ESP.restart();
    }

    ArduinoOTA_setup();

    set_indicator_on();

    randomSeed(millis());
}

void halloween_loop() {
    current_millis = millis();

    if (Serial.available() > 0) {
        cmd = Serial.read();
    }

    if (cmd) {
        Serial.print("command: ");
        Serial.println(cmd);

        switch (cmd) {
            case 'r':
                case_number(255);
                break;
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                case_number(cmd - '0');
                break;

            case 'o': // on
                remote_enabled = 1;
                set_indicator_on();
                case_o();
                break;
            case 'k': // kill
                remote_enabled = 0;
                set_indicator_off();
                case_k();
                break;

            case 's': // stealth
                if (stealth < 255) stealth = 1; // If stealth is set to 255, stealth is "permanent", i.e. to controlled by base
                digitalWrite(LED_PIN, indicator_state | stealth | remote_enabled == 0);
                break;
            case 'S': // NOT stealth
                if (stealth < 255) stealth = 0; // If stealth is set to 255, stealth is "permanent", i.e. to controlled by base
                digitalWrite(LED_PIN, indicator_state | stealth | remote_enabled == 0);
                break;

            default:
                case_default(cmd);
                break;
        }
        cmd = 0;
    }

    if (current_millis - connection_check_timer >= CONNECTION_CHECK_PERIOD) {
        connection_check_timer = current_millis;
        if (WiFi.status() == WL_CONNECTED)  {
            if (!mqttClient.connected()) {
                Serial.println("No MQTT... restarting...");
                ESP.restart();
            }
        } else {
            Serial.println("No WiFi... restarting...");
            ESP.restart();
        }
    }

    mqttClient.loop();
    ArduinoOTA.handle();
}

void set_indicator_on() {
    // LOW = led on
    indicator_state = LOW;
    digitalWrite(LED_PIN, indicator_state | stealth | remote_enabled == 0);
}

void set_indicator_off() {
    indicator_state = HIGH;
    digitalWrite(LED_PIN, HIGH);
}

void ArduinoOTA_setup() {
    ArduinoOTA.setHostname(node_id);

    ArduinoOTA.onStart([]() {
        Serial.println("\nStarting OTA");
        OTA_onStart();
        set_indicator_off(); // digitalWrite(LED_PIN, HIGH);
    });

    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) {
            Serial.println("Auth Failed");
        } else if (error == OTA_BEGIN_ERROR) {
            Serial.println("Begin Failed");
        } else if (error == OTA_CONNECT_ERROR) {
            Serial.println("Connect Failed");
        } else if (error == OTA_RECEIVE_ERROR) {
            Serial.println("Receive Failed");
        } else if (error == OTA_END_ERROR) {
            Serial.println("End Failed");
        }
    });

    ArduinoOTA.begin();
}
