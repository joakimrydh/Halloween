
#include "dfplayer.h"

SoftwareSerial mySerial(D6, D5); // RX, TX

const char *cmd_descr[] = {
    "INVALID!",             // 0x00 this is not a command, only here to offset array.
    "next",                 // 0x01
    "prev",                 // 0x02
    "set track",            // 0x03
    "vol+",                 // 0x04
    "vol-",                 // 0x05
    "set vol",              // 0x06
    "set EQ",               // 0x07
    "set playback mode",    // 0x08
    "set source",           // 0x09
    "standby",              // 0x0a
    "power on",             // 0x0b
    "reset",                // 0x0c
    "play",                 // 0x0d
    "pause",                // 0x0e
    "set folder & play",    // 0x0f
    "set vol (2)",          // 0x10
    "repeat",               // 0x11

    "media in",             // 0x12 (0x3a)
    "media out",            // 0x13 (0x3b)
    "ended U track",        // 0x14 (0x3c)
    "ended TF track",       // 0x15 (0x3d)
    "ended flash track",    // 0x16 (0x3e)
    "init",                 // 0x17 (0x3f)
    "error, resend",        // 0x18 (0x40)
    "response",             // 0x19 (0x41)
    "Q status",             // 0x1a (0x42)
    "Q vol",                // 0x1b (0x43)
    "Q eq",                 // 0x1c (0x44)
    "Q playback mode",      // 0x1d (0x45)
    "Q sw v",               // 0x1e (0x46)
    "Q TF count",           // 0x1f (0x47)
    "Q U count",            // 0x20 (0x48)
    "Q flash count",        // 0x21 (0x49)
    "keep on",              // 0x22 (0x4a) ???
    "Q curr TF track",      // 0x23 (0x4b)
    "Q curr U track",       // 0x24 (0x4c)
    "Q curr flash track",   // 0x25 (0x4d)
    "Q track count",        // 0x26 (0x4e)
};

// $S VER Len CMD Feedback param1 param2 checksum $O
// 7E FF  6   x   0        y      y      z        EF
uint8_t command_buffer[] = {0x7e, 0xFF, 0x6, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xEF};
uint8_t response_buffer[] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
uint8_t response_index = 0;
bool response_done = false;

uint8_t track_count = 0;
bool playing = false;
uint8_t current_track = 0;

// print info from the current command buffer
void print_cmd_info(bool ln) {
    uint8_t cmd = command_buffer[3];
    _print_info(cmd);

    if (cmd == CMD_SET_FOLDER_AND_PLAY) {
        Serial.print(" f:");
        Serial.print(command_buffer[5]);
        Serial.print(" t:");
        Serial.print(command_buffer[6]);

        playing = true;
        current_track = command_buffer[6];
    }
    if (cmd == CMD_PLAY) {
        playing = true;
        current_track = 255;
    }
    if (cmd == CMD_PAUSE) {
        playing = false;
        current_track = 0;
    }

    if (ln) Serial.println("");
}

// print info from the current command buffer
void print_resp_info(bool ln) {
    uint8_t cmd = response_buffer[3];
    _print_info(cmd);

    if (cmd == CMD_MEDIA_IN || cmd == CMD_MEDIA_OUT) {
        if (response_buffer[6] & 1) Serial.print(" U-disc");
        if (response_buffer[6] & 2) Serial.print(" TF-card");
    }

    if (cmd == CMD_ENDED_U_TRACK || cmd == CMD_ENDED_TF_TRACK || cmd == CMD_ENDED_FLASH_TRACK) {
        Serial.print(" ");
        Serial.print(response_buffer[6]);
    }

    if (cmd == CMD_INIT) {
        if (response_buffer[6] & 1) Serial.print(" U-disc");
        if (response_buffer[6] & 2) Serial.print(" TF-card");
        if (response_buffer[6] & 4) Serial.print(" PC");
        if (response_buffer[6] & 8) Serial.print(" flash");
    }

    if (cmd >= CMD_QUERY_STATUS) {
        Serial.print(" ");
        Serial.print(response_buffer[5]);
        Serial.print(" ");
        Serial.print(response_buffer[6]);
    }
    if (ln) Serial.println("");
}

void _print_info(uint8_t cmd) {
    if (cmd <= 0x11) {
        Serial.print(cmd_descr[cmd]);
    } else {
        Serial.print(cmd_descr[cmd-0x28]); // Command at index 0x12 is cmd 0x3a, (0x3a-0x12=0x28)
    }
}

//calc checksum (1~6 byte)
uint16_t get_checksum (uint8_t *thebuf) {
	uint16_t sum = 0;
	for (int i=1; i<7; i++) {
		sum += thebuf[i];
	}
	return -sum;
}

void set_buffer_end () {
	uint16_t sum = 0;
	for (int i=1; i<7; i++) {
		sum -= command_buffer[i];
	}
	*(command_buffer+7) = (uint8_t)(sum>>8);
	*(command_buffer+8) = (uint8_t)sum;
	*(command_buffer+9) = 0xef;
}

void send_cmd(uint8_t cmd, uint16_t data, bool response) {
    command_buffer[3] = cmd;
    command_buffer[4] = response;
	command_buffer[5] = (uint8_t)(data>>8);
	command_buffer[6] = (uint8_t)data;

    set_buffer_end();
    Serial.print("Command: ");
    for (byte i=0;i<10;i++) {
        mySerial.write(command_buffer[i]);
        Serial.print(command_buffer[i], HEX);Serial.print(" ");
    }
    Serial.println("");
    print_cmd_info();
}

void send_cmd_wait(uint8_t cmd, uint16_t data) {
    send_cmd(cmd, data, true);

    while (!response_done) {
        if (mySerial.available() > 0) {
            char data = mySerial.read();
            response_buffer[response_index++] = data;
            if (data == 0xef) {
                response_done = true;
            }
        }
    }
    handle_response();
}

void handle_response() {
    if (response_done) {
        Serial.print("Response: ");
        for (byte i=0;i<response_index;i++) {
            Serial.print(response_buffer[i], HEX);Serial.print(" ");
        }
        Serial.println("");
        print_resp_info();
        response_index = 0;
        response_done = false;

        switch (response_buffer[3]) {
            case CMD_QUERY_TF_TRACK_COUNT:
            case CMD_QUERY_U_TRACK_COUNT:
            case CMD_QUERY_FLASH_TRACK_COUNT:
            case CMD_QUERY_TRACK_COUNT:
                track_count = response_buffer[6];
                break;

            case CMD_ENDED_U_TRACK:
            case CMD_ENDED_TF_TRACK:
            case CMD_ENDED_FLASH_TRACK:
            case CMD_ERROR:
                playing = false;
                current_track = 0;
                break;
        }
    }
}
