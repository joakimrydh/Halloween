
#ifndef DFPLAYER_H
#define DFPLAYER_H

#include <Arduino.h>
#include <SoftwareSerial.h>

#define CMD_NEXT_TRACK 0x1
#define CMD_PREV_TRACK 0x2
#define CMD_SET_TRACK 0x3
#define CMD_INC_VOLUME 0x4
#define CMD_DEC_VOLUME 0x5
#define CMD_SET_VOLUME 0x6
#define CMD_SET_EQ 0x7
#define CMD_SET_PLAYBACK_MODE 0x8
#define CMD_SET_SOURCE 0x9
#define CMD_STANDBY 0xa
#define CMD_POWER_ON 0xb
#define CMD_RESET 0xc
#define CMD_PLAY 0xd
#define CMD_PAUSE 0xe
#define CMD_SET_FOLDER_AND_PLAY 0xf
#define CMD_SET_VOLUME_2 0x10
#define CMD_SET_REPEAT 0x11

#define CMD_MEDIA_IN 0x3a
#define CMD_MEDIA_OUT 0x3b
#define CMD_ENDED_U_TRACK 0x3c
#define CMD_ENDED_TF_TRACK 0x3d
#define CMD_ENDED_FLASH_TRACK 0x3e
#define CMD_INIT 0x3f
#define CMD_ERROR 0x40
#define CMD_RESPONSE 0x41
#define CMD_QUERY_STATUS 0x42
#define CMD_QUERY_VOLUME 0x43
#define CMD_QUERY_EQ 0x44
#define CMD_QUERY_PLAYBACK_MODE 0x45
#define CMD_QUERY_SW_VERSION 0x46
#define CMD_QUERY_TF_TRACK_COUNT 0x47
#define CMD_QUERY_U_TRACK_COUNT 0x48
#define CMD_QUERY_FLASH_TRACK_COUNT 0x49
#define CMD_KEEP_ON 0x4a
#define CMD_QUERY_CURRENT_TF_TRACK 0x4b
#define CMD_QUERY_CURRENT_U_TRACK 0x4c
#define CMD_QUERY_CURRENT_FLASH_TRACK 0x4d
#define CMD_QUERY_TRACK_COUNT 0x4e

extern const char *cmd_descr[];

extern SoftwareSerial mySerial;

// $S VER Len CMD Feedback param1 param2 checksum $O
// 7E FF  6   x   0        y      y      z        EF
extern uint8_t command_buffer[10];
extern uint8_t response_buffer[10];
extern uint8_t response_index;
extern bool response_done;

extern uint8_t track_count;
extern bool playing;
extern uint8_t current_track;

void print_cmd_info(bool ln=true);
void print_resp_info(bool ln=true);
void _print_info(uint8_t cmd);
uint16_t get_checksum (uint8_t *thebuf);
void set_buffer_end ();
void send_cmd(uint8_t cmd, uint16_t data=0, bool response=false);
void send_cmd_wait(uint8_t cmd, uint16_t data=0);
void handle_response();

#endif
