
#include "dfplayer.h"

#include <halloween_base.h>

bool _playing = true;

void setup () {
    halloween_setup("sound");

	mySerial.begin(9600);
    delay(500);
    send_cmd_wait(CMD_RESET);
    delay(500);
    send_cmd_wait(CMD_SET_SOURCE, 0x1); // Specify playback source, Memory card
    delay(500);
    send_cmd_wait(CMD_QUERY_U_TRACK_COUNT); // Read number of tracks so that random works correctly
    delay(500);
    send_cmd(CMD_SET_VOLUME, 0x1e);
}

void loop () {
    halloween_loop();

    if (mySerial.available() > 0) {
        char data = mySerial.read();
        response_buffer[response_index++] = data;
        if (data == 0xef) {
            response_done = true;
        }
    }

    handle_response();

    if (_playing != playing) {
        _playing = playing;
        char buffer[4];
        itoa(current_track, buffer, 10);
        mqttClient.publish(MQTT::Publish(node_topic, buffer).set_retain(true));
    }
}

void case_number(uint8_t nbr) {
    Serial.print("case_number(");
    Serial.print(nbr);
    Serial.println(")");
    if (remote_enabled && !playing) {
        if (nbr < 255) {
            current_track = cmd - '0';
            send_cmd(CMD_SET_FOLDER_AND_PLAY, 0x100 + current_track);
        } else {
            current_track = random(1, track_count+1);
            send_cmd(CMD_SET_FOLDER_AND_PLAY, 0x100 + current_track);
        }
    }
}

void case_o(){}
void case_k(){
    send_cmd(CMD_PAUSE);
}
void case_default(uint8_t nbr){
    switch (nbr) {
        case '+': // Inc volume
            send_cmd(CMD_INC_VOLUME);
            break;
        case '-': // Dec volume
            send_cmd(CMD_DEC_VOLUME);
            break;
        case 'a':
            send_cmd(CMD_SET_VOLUME, 0x1);
            break;
        case 'b':
            send_cmd(CMD_SET_VOLUME, 0x6);
            break;
        case 'c':
            send_cmd(CMD_SET_VOLUME, 0xb);
            break;
        case 'd':
            send_cmd(CMD_SET_VOLUME, 0x10);
            break;
        case 'e':
            send_cmd(CMD_SET_VOLUME, 0x15);
            break;
        case 'f':
            send_cmd(CMD_SET_VOLUME, 0x1a);
            break;
        case 'g':
            send_cmd(CMD_SET_VOLUME, 0x1e);
            break;
        case 'v':
            send_cmd(CMD_QUERY_VOLUME);
            break;

        case 'p': // Play
            send_cmd(CMD_PLAY);
            break;
        case 'P': // Pause
            send_cmd(CMD_PAUSE);
            break;
        case '>': // Next
            send_cmd(CMD_NEXT_TRACK);
            break;
        case '<': // Previous
            send_cmd(CMD_PREV_TRACK);
            break;
    }
}

void OTA_onStart() {
    send_cmd(CMD_PAUSE);
}
