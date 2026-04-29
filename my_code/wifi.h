#ifndef __WIFI_H__
#define __WIFI_H__

#include "main.h"

void wifi_ap_init(void);
void wifi_sta_init(void);
void wifi_send_data(uint8_t* data, uint16_t len);
void clear_wifi_total_data(void);
void match_real_command(void);
void clear_real_wifi_total_data(void);

extern uint8_t wifi_data;
extern uint8_t wifi_total_data[255];
extern volatile uint16_t wifi_total_data_len;
extern volatile uint8_t wifi_data_received;
extern uint8_t real_wifi_total_data[255];
extern volatile uint8_t real_wifi_total_data_len;

#endif