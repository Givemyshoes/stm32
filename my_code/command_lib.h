#ifndef COMMAND_LIB_H
#define COMMAND_LIB_H

#include "main.h"

void open_light(void);
void close_light(void);
void set_pa8_high(void);
void check_command(uint8_t* wifi_total_data);
void clear_wifi_total_data(void);

#endif
