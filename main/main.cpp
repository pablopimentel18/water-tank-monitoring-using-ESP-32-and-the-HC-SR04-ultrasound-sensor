#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "SensorDistancia.h"
#include "WIFI.h"
#include "secrets.h"
#include <cstdint>
#include "MQTT.h"
#include "Tanque.h"

static constexpr const char* TOPICO_COMANDOS = "grupo24103807_comandos";
static constexpr const char* TOPICO_RESPOSTA = "grupo24103807_tanque";

// Dimensoes da maquete (ajuste apos calibrar com a caneca vazia)
static constexpr float DISTANCIA_FUNDO_CM = 8.11f;
static constexpr float RAIO_INTERNO_CM = 5.00f;

static void tratarComando(const std::string& mensagem,
                          SensorDistancia& sensor,
                          const Tanque& tanque,
                          MQTT& mqtt) {
    if (mensagem != "leia distancia" && mensagem != "leia altura" && mensagem != "leia litros") {
        mqtt.publicar(TOPICO_RESPOSTA,
                      "Comando invalido. Use: leia distancia | leia altura | leia litros");
        return;
    }

    float distancia = sensor.medirDistancia();
    if (distancia < 0.0f) {
        mqtt.publicar(TOPICO_RESPOSTA, "Erro na leitura do sensor HC-SR04");
        return;
    }

    char buffer[96];

    if (mensagem == "leia distancia") {
        snprintf(buffer, sizeof(buffer), "Distancia: %.2f cm", distancia);
    } else if (mensagem == "leia altura") {
        float altura = tanque.calcularAltura(distancia);
        snprintf(buffer, sizeof(buffer), "Altura da agua: %.2f cm", altura);
    } else if (mensagem == "leia litros") {
        float litros = tanque.calcularLitros(distancia);
        snprintf(buffer, sizeof(buffer), "Volume: %.3f L (%.0f mL)", litros, litros * 1000.0f);
    }

    mqtt.publicar(TOPICO_RESPOSTA, buffer);
}

extern "C" void app_main(void) {
    SensorDistancia sensor(GPIO_NUM_33, GPIO_NUM_32);
    Tanque tanque(DISTANCIA_FUNDO_CM, RAIO_INTERNO_CM);
    WIFI wifi(WIFI_SSID, WIFI_PASS);
    MQTT mqtt("mqtt://broker.emqx.io:1883");

    mqtt.definirCallback([&](const std::string& topico, const std::string& mensagem) {
        (void)topico;
        tratarComando(mensagem, sensor, tanque, mqtt);
    });

    mqtt.inscrever(TOPICO_COMANDOS);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
