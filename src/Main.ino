/**
 * @brief Main entry point for the ESP32-based home monitoring system using MQTT.
 * @author Pasakorn Tiwatthanont
 *
 * Bug: arduino-vscode cannot find the header named with alphabet comming before the main .ino file.
 */
#include "Main.h"


/**
 * @brief Setup function of Arduino sketch
 *
 */
void setup() {
    vTaskDelay(3000 / portTICK_PERIOD_MS);  // Wait debugging console

    connect_wifi();
    connect_mqtt();

    ets_printf("[%s::%s] Initialized @rev: %s" ENDL, __FILENAME__, __FUNCTION__, __GIT_SHA1_ID__);
}


/**
 * @brief Loop function of Arduino sketch
 *
 */
void loop() {
    // Maintain WiFi and MQTT connections
    if (!is_wifi_connected()) {
        ets_printf("[%s::%s] Reconnect WiFi" ENDL, __FILENAME__, __FUNCTION__);
        connect_wifi();
    }

    if (!is_mqtt_connected()) {
        ets_printf("[%s::%s] Reconnect MQTT" ENDL, __FILENAME__, __FUNCTION__);
        connect_mqtt();
    }

    if (!operate_mqtt_tasks()) {
        ets_printf("[%s::%s] MQTT loop failed" ENDL, __FILENAME__, __FUNCTION__);
        return;
    }

    // Publish metrics at regular intervals
    static unsigned long last_publish_ms = 0;
    unsigned long now = millis();

    if (now - last_publish_ms >= MQTT_PUBLISH_INTERVAL_MS) {
        last_publish_ms = now;
        char published_buffer[256];
        publish_metrics(published_buffer, sizeof(published_buffer));
        if (published_buffer[0] != '\0') {
            ets_printf("[%s::%s] Published metrics: %s" ENDL ENDL, __FILENAME__, __FUNCTION__, published_buffer);
        }
    }

    taskYIELD();
}
