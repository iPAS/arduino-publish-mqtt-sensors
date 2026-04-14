/**
 * @brief Network management for ESP32-based home monitoring system using MQTT.
 * @author Pasakorn Tiwatthanont
 */
#ifndef __NETWORK_H__
#define __NETWORK_H__


#include "global.h"


void connect_wifi(void);
bool is_wifi_connected(void);

bool connect_mqtt(void);
bool is_mqtt_connected(void);
bool operate_mqtt_tasks(void);

void publish_metrics(char *published_buffer, size_t buffer_max_size);


#endif  // __NETWORK_H__
