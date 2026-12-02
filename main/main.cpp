#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "SensorDistancia.h"
#include "WIFI.h"
#include "secrets.h"
#include <cstdint>

extern "C" void app_main(void){
    
    WIFI meuWiFi(WIFI_SSID, WIFI_PASS);
    printf("Conectado ao Wi-Fi com sucesso!\n");
    SensorDistancia sensor(GPIO_NUM_33, GPIO_NUM_32);

    while (1) {
        float distancia = sensor.medirDistancia();
        if (distancia < 0) {
            printf("Erro ao medir a distância\n");
        } else {
            printf("Distância medida: %.2f cm\n", distancia);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


