#ifndef MQTT_H
#define MQTT_H

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "mqtt_client.h"
#include <string>
#include <vector>
#include <functional>

class MQTT {
    public:
        using MensagemCallback = std::function<void(const std::string& topico, const std::string& mensagem)>;

        MQTT(const char* brokerUri);
        ~MQTT();

        void publicar(const std::string& topico, const std::string& mensagem, int qos = 1, int retain = 0);
        void inscrever(const std::string& topico, int qos = 1);
        void definirCallback(MensagemCallback callback);
        bool estaConectado() const;

    private:
        struct Assinatura {
            std::string topico;
            int qos;
        };

        esp_mqtt_client_handle_t client;
        EventGroupHandle_t mqttEventGroup;
        std::vector<Assinatura> assinaturas;
        MensagemCallback aoReceberMensagem;

        static constexpr EventBits_t MQTT_CONNECTED_BIT = BIT0;
        static constexpr const char* TAG = "MQTT";

        static void eventHandler(void* arg, esp_event_base_t base,
                                 int32_t event_id, void* event_data);
};

#endif