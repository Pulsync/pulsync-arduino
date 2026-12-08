/**
 * Pulsync — native ESP-IDF example
 *
 * Same high-level API as Arduino: setWiFi / begin / loop / enableAP.
 * Sketch HTTP runs on port 8080 (port 80 is reserved for the config portal).
 *
 * Replace WiFi SSID/password and the pairing code before flashing.
 */

#include <Pulsync.h>
#include "esp_log.h"
#include "esp_http_server.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "idf_basic";
static httpd_handle_t s_httpd = nullptr;

static esp_err_t root_get_handler(httpd_req_t *req) {
    const char *resp = "Pulsync IDF example — SoftAP HTTP on :8080\n";
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);
}

static void start_sketch_httpd(void) {
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 8080;
    config.ctrl_port = 8081;

    if (httpd_start(&s_httpd, &config) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to start sketch HTTP server on 8080");
        return;
    }

    httpd_uri_t root = {
        .uri = "/",
        .method = HTTP_GET,
        .handler = root_get_handler,
        .user_ctx = nullptr,
    };
    httpd_register_uri_handler(s_httpd, &root);
    ESP_LOGI(TAG, "Sketch HTTP listening on http://%s:8080/", Pulsync.getAPIP());
}

extern "C" void app_main(void) {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    Pulsync.setVersion("0.3.6-idf");
    Pulsync.setWiFi("YourSSID", "YourPassword");
    if (!Pulsync.begin("PUL-XXXXXX")) {
        ESP_LOGE(TAG, "Pulsync.begin() failed (NVS?)");
        return;
    }

    /* Shared SoftAP for sketch HTTP. Config portal keeps port 80. */
    if (Pulsync.enableAP("Pulsync-Demo", nullptr)) {
        start_sketch_httpd();
    } else {
        ESP_LOGW(TAG, "enableAP failed — continuing without SoftAP");
    }

    Pulsync.setInterval([]() {
        Pulsync.send("uptime_s", (int)(pulsync_millis() / 1000));
    }, 5000);

    for (;;) {
        Pulsync.loop();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
