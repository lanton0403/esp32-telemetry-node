#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

static const char *TAG = "TELEMETRY";

typedef struct {
    float temperature;
    float humidity;
    uint32_t timestamp_ms;
} telemetry_data_t;

// Biến giữ địa chỉ của Queue (dùng chung cho 2 task)
static QueueHandle_t telemetry_queue = NULL;

void sensor_task(void *pvParameters) {
    telemetry_data_t data = {
        .temperature = 25.0f,
        .humidity = 60.0f,
        .timestamp_ms = 0
    };

    while (1) {
        // TODO 1: Tăng data.temperature, data.timestamp_ms lên
        data.temperature += 0.1f;
        if (data.temperature >= 30.0f){
            data.temperature = 25.0f;
        }

        data.timestamp_ms += 1000;
        // Đẩy bản sao của 'data' vào queue, chờ tối đa 100ms nếu queue đầy
        if (xQueueSend(telemetry_queue, &data, pdMS_TO_TICKS(100)) != pdPASS) {
            ESP_LOGW(TAG, "Queue day, khong gui duoc!");
        }

        // Ngủ 1000ms (1 giây)
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void display_task(void *pvParameters) {
    telemetry_data_t rx_data;

    while (1) {
        // Đứng chờ mãi mãi (portMAX_DELAY) cho tới khi có dữ liệu trong queue
        if (xQueueReceive(telemetry_queue, &rx_data, portMAX_DELAY) == pdPASS) {
            // TODO 2: Dùng ESP_LOGI(TAG, ...) để in rx_data ra màn hình
            ESP_LOGI(TAG, "Temperature: %.2f|Humidity: %.2f%%|Timestamp(ms): %lu\n", rx_data.temperature, rx_data.humidity, rx_data.timestamp_ms);
        }
    }
}

void app_main(void) {
    // 1. Tạo queue chứa tối đa 5 phần tử, mỗi phần tử có kích thước bằng telemetry_data_t
    telemetry_queue = xQueueCreate(5, sizeof(telemetry_data_t));
    if (telemetry_queue == NULL) {
        ESP_LOGE(TAG, "Tao queue that bai!");
        return;
    }

    // 2. Khởi chạy 2 task
    xTaskCreate(sensor_task, "sensor_task", 4096, NULL, 5, NULL);
    xTaskCreate(display_task, "display_task", 4096, NULL, 5, NULL);
}