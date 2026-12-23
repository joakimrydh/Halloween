
#define FASTLED_INTERNAL        // Suppress build banner
#include <FastLED.h>

#define NUM_LEDS            4   // FastLED definitions
#define NUM_CANDLE_LEDS     2
#define DATA_PIN            4
#define CLK_PIN             5

#include <halloween_base.h>

byte active_color = 0;
byte _active_color = 255; // Set last active color different from active color to trigger a message
unsigned long active_timer;
const unsigned long ACTIVE_PERIOD = 1000UL * 15;

unsigned long led_update_timer;
const unsigned long LED_UPDATE_PERIOD = 20UL;

// Frame buffer for FastLED
CRGB g_LEDs[NUM_LEDS] = {0};

const byte NUM_COLORS = 6;
const CRGB cooling[NUM_COLORS] = {
    CRGB(10, 10, 10),
    CRGB(255, 255, 255),
    CRGB(255, 255, 255),
    CRGB(255, 255, 255),
    CRGB(255, 255, 255),
    CRGB(255, 255, 255),
};
const CRGB heating[NUM_COLORS] = {
    CRGB(50, 20, 0),
    CRGB(255, 0, 0),
    CRGB(0, 255, 0),
    CRGB(0, 0, 255),
    CRGB(50, 0, 255),
    CRGB(255, 128, 255),
};

void setup () {
    halloween_setup("pumpkin1");

    FastLED.addLeds<WS2801, DATA_PIN, CLK_PIN, RGB>(g_LEDs, NUM_LEDS);//.setCorrection( CRGB(255, 60, 255) );
    FastLED.setBrightness(255);
}

void loop () {
    halloween_loop();

    if (current_millis - led_update_timer >= LED_UPDATE_PERIOD) {
        led_update_timer = current_millis;
        for (byte i=0;i<NUM_CANDLE_LEDS;i++) {
            FastLED.leds()[i] -= cooling[active_color];

            if (random(100) < 50) {
                if (remote_enabled) {
                    FastLED.leds()[i] += heating[active_color];
                }
            }
        }
        if (remote_enabled && active_color) {
            for (byte i=NUM_CANDLE_LEDS;i<NUM_LEDS;i++) {
                FastLED.leds()[i] -= cooling[active_color];

                if (random(100) < 50) {
                    FastLED.leds()[i] += heating[active_color];
                }
            }
            FastLED.show(255);
        } else {
            for (byte i=2;i<NUM_LEDS;i++) {
                FastLED.leds()[i] -= cooling[0];
            }
            FastLED.show(25);
        }
    }

    if (active_color && current_millis - active_timer >= ACTIVE_PERIOD) {
        active_color = 0;
    }

    if (_active_color != active_color) {
        _active_color = active_color;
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
        if (nbr < 255) {
            active_color = nbr;
            if (active_color >= NUM_COLORS) active_color = 0;
        } else {
            active_color = random(1, NUM_COLORS);
        }
        Serial.print("active_color ");
        Serial.println(active_color);
        active_timer = current_millis;
    }
}

void case_o(){}
void case_k(){}
void case_default(uint8_t nbr){}

void OTA_onStart() {
    FastLED.clear();
    FastLED.show(0);
}
