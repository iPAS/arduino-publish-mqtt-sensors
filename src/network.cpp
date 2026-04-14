/**
 * @brief Network management for ESP32-based home monitoring system using MQTT.
 * @author Pasakorn Tiwatthanont
 */
#include "network.h"


WiFiClient wifi_client;
PubSubClient mqtt_client(wifi_client);


/**
 * @brief Connect to WiFi network using credentials defined in config.h.
 *
 */
void connect_wifi() {
    if (WiFi.status() == WL_CONNECTED) {
        return;
    }

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }
}


/**
 * @brief Check if WiFi is currently connected.
 *
 * @return true if WiFi is connected
 * @return false if WiFi is not connected
 */
bool is_wifi_connected() {
    return WiFi.status() == WL_CONNECTED;
}


/**
 * @brief Connect to MQTT broker using credentials defined in config.h.
 *
 * @return true if connection is successful
 * @return false if connection fails
 */
bool connect_mqtt() {
    mqtt_client.setServer(MQTT_BROKER_ADDRESS, MQTT_BROKER_PORT);

    while (!mqtt_client.connected()) {
        bool ok = mqtt_client.connect(
            MQTT_CLIENT_ID,
            MQTT_USERNAME,
            MQTT_PASSWORD,
            MQTT_STATUS_TOPIC,
            0,
            true,
            "offline"
        );

        if (ok) {
            mqtt_client.publish(MQTT_STATUS_TOPIC, "online", true);
            ets_printf("[%s::%s] Connected to MQTT broker" ENDL, __FILENAME__, __FUNCTION__);
            return true;
        }

        ets_printf("[%s::%s] Failed to connect to MQTT broker" ENDL, __FILENAME__, __FUNCTION__);
        vTaskDelay(2000 / portTICK_PERIOD_MS);  // Wait debugging console
    }

    return true;
}


/**
 * @brief Check if MQTT client is currently connected.
 *
 * @return true if MQTT client is connected
 * @return false if MQTT client is not connected
 */
bool is_mqtt_connected() {
    return mqtt_client.connected();
}


/**
 * @brief Maintain MQTT connection by calling loop() method.
 *
 * @return true if succeeded
 * @return false if loop() failed e.g. due to disconnection
 */
bool operate_mqtt_tasks() {
    return mqtt_client.loop();
}


/**
 * @brief Publish monitoring metrics to MQTT topic defined in config.h.
 *
 */
void publish_metrics(char *published_buffer, size_t buffer_max_size) {
    long wifi_rssi_dbm = WiFi.RSSI();
    unsigned long heap_free_bytes = ESP.getFreeHeap();
    unsigned long uptime_seconds = millis() / 1000UL;

    char payload[256];
    int written = snprintf(
        payload,
        sizeof(payload),
        "{\"wifi_rssi_dbm\":%ld,\"heap_free_bytes\":%lu,\"uptime_seconds\":%lu}",
        wifi_rssi_dbm,
        heap_free_bytes,
        uptime_seconds
    );

    if (written > 0 && written < (int)sizeof(payload)) {
        mqtt_client.publish(MQTT_TOPIC, payload, false);
        if (published_buffer != nullptr && buffer_max_size > 0) {
            strncpy(published_buffer, payload, buffer_max_size - 1);
            published_buffer[buffer_max_size - 1] = '\0';
        }
    }
}
