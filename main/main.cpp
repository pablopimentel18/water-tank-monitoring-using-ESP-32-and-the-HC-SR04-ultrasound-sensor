#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "SensorDistancia.h"
#include "WIFI.h"
#include "secrets.h"
#include <cstdint>
#include "MQTT.h"
#include "SensorDistancia.h"
#include "secrets.h"

extern "C" void app_main(void) {
    SensorDistancia sensor(GPIO_NUM_33, GPIO_NUM_32);
    WIFI wifi(WIFI_SSID, WIFI_PASS);
    MQTT mqtt("mqtt://broker.emqx.io:1883");

    mqtt.definirCallback([&](const std::string& topico, const std::string& mensagem) {
        if (mensagem == "leia") {
            float d = sensor.medirDistancia();
            char buffer[32];
            snprintf(buffer, sizeof(buffer), "%.2f", d);
            mqtt.publicar("ufsc/tanque_pablo/distancia", buffer);
        }
    });

    mqtt.inscrever("ufsc/tanque_pablo/comando");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

