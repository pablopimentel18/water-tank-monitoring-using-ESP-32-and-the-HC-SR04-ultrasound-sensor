#include "MQTT.h"
#include "esp_log.h"

MQTT::MQTT(const char* brokerUri) : client(nullptr), mqttEventGroup(nullptr) {
    this->mqttEventGroup = xEventGroupCreate();

    esp_mqtt_client_config_t mqtt_cfg = {};
    mqtt_cfg.broker.address.uri = brokerUri;

    this->client = esp_mqtt_client_init(&mqtt_cfg);
    if (this->client == nullptr) {
        ESP_LOGE(TAG, "Falha ao inicializar o cliente MQTT");
        return;
    }

    ESP_ERROR_CHECK(esp_mqtt_client_register_event(
        this->client,
        MQTT_EVENT_ANY,
        &MQTT::eventHandler,
        this
    ));

    ESP_ERROR_CHECK(esp_mqtt_client_start(this->client));

    ESP_LOGI(TAG, "Aguardando conexao com o broker %s...", brokerUri);
    xEventGroupWaitBits(
        this->mqttEventGroup,
        MQTT_CONNECTED_BIT,
        pdFALSE,
        pdTRUE,
        portMAX_DELAY
    );
}

MQTT::~MQTT() {
    if (this->client != nullptr) {
        esp_mqtt_client_stop(this->client);
        esp_mqtt_client_destroy(this->client);
    }
    if (this->mqttEventGroup != nullptr) {
        vEventGroupDelete(this->mqttEventGroup);
    }
}

void MQTT::publicar(const std::string& topico, const std::string& mensagem, int qos, int retain) {
    if (!estaConectado()) {
        ESP_LOGW(TAG, "Ignorando publicacao: cliente MQTT desconectado.");
        return;
    }

    int msg_id = esp_mqtt_client_publish(
        this->client,
        topico.c_str(),
        mensagem.c_str(),
        static_cast<int>(mensagem.length()),
        qos,
        retain
    );

    if (msg_id < 0) {
        ESP_LOGE(TAG, "Erro ao publicar no topico %s", topico.c_str());
    } else {
        ESP_LOGI(TAG, "Publicado [%s]: %s (msg_id=%d)", topico.c_str(), mensagem.c_str(), msg_id);
    }
}

void MQTT::inscrever(const std::string& topico, int qos) {
    this->assinaturas.push_back({topico, qos});

    if (estaConectado()) {
        int msg_id = esp_mqtt_client_subscribe(this->client, topico.c_str(), qos);
        ESP_LOGI(TAG, "Inscrito no topico %s (msg_id=%d)", topico.c_str(), msg_id);
    }
}

void MQTT::definirCallback(MensagemCallback callback) {
    this->aoReceberMensagem = std::move(callback);
}

bool MQTT::estaConectado() const {
    if (this->mqttEventGroup == nullptr) {
        return false;
    }
    EventBits_t bits = xEventGroupGetBits(this->mqttEventGroup);
    return (bits & MQTT_CONNECTED_BIT) != 0;
}

void MQTT::eventHandler(void* arg, esp_event_base_t base, int32_t event_id, void* event_data) {
    static_cast<void>(base);
    MQTT* self = static_cast<MQTT*>(arg);
    esp_mqtt_event_handle_t event = static_cast<esp_mqtt_event_handle_t>(event_data);

    switch (static_cast<esp_mqtt_event_id_t>(event_id)) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Conectado ao broker MQTT!");
            xEventGroupSetBits(self->mqttEventGroup, MQTT_CONNECTED_BIT);

            for (const auto& assinatura : self->assinaturas) {
                int msg_id = esp_mqtt_client_subscribe(
                    self->client,
                    assinatura.topico.c_str(),
                    assinatura.qos
                );
                ESP_LOGI(TAG, "Re-inscrito em %s (msg_id=%d)", assinatura.topico.c_str(), msg_id);
            }
            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Desconectado do broker MQTT. Reconectando automaticamente...");
            xEventGroupClearBits(self->mqttEventGroup, MQTT_CONNECTED_BIT);
            break;

        case MQTT_EVENT_DATA: {
            std::string topico = (event->topic != nullptr && event->topic_len > 0)
                                 ? std::string(event->topic, event->topic_len)
                                 : "";
            std::string mensagem = (event->data != nullptr && event->data_len > 0)
                                   ? std::string(event->data, event->data_len)
                                   : "";

            ESP_LOGI(TAG, "Mensagem recebida [%s]: %s", topico.c_str(), mensagem.c_str());

            if (self->aoReceberMensagem) {
                self->aoReceberMensagem(topico, mensagem);
            }
            break;
        }

        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "Erro no cliente MQTT (tipo=%d)", event->error_handle->error_type);
            break;

        default:
            break;
    }
}