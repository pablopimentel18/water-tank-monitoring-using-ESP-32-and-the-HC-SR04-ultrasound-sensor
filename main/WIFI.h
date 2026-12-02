#ifndef wifi_h
#define wifi_h

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_event.h"


class WIFI{

    public: 
        WIFI(const char* ssid, const char* password);
    private:
        EventGroupHandle_t wifiEventGroup;
        static constexpr EventBits_t WIFI_CONNECTED_BIT = BIT0;
        static void eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);

};

#endif 