#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

#include "ring_buffer.h"

#define TELEMETRY_QUEUE_LEN      5
#define HISTORY_BUFFER_CAPACITY  10
#define SENSOR_SAMPLE_PERIOD_MS  1000
#define QUEUE_SEND_TIMEOUT_MS    100
#define TASK_STACK_SIZE          4096
#define TASK_PRIORITY            5

static const char *TAG = "TELEMETRY";
static QueueHandle_t telemetry_queue = NULL;

static void logger_task(void *pvParameters) {
    (void)pvParameters;

    static telemetry_data_t history_buf[HISTORY_BUFFER_CAPACITY];
    static ring_buffer_t history_rb;
    rb_init(&history_rb, history_buf, HISTORY_BUFFER_CAPACITY);

    telemetry_data_t rx_data;

    while (1) {
        if (xQueueReceive(telemetry_queue, &rx_data, portMAX_DELAY) == pdPASS) {
            rb_push(&history_rb, &rx_data);

            size_t count = rb_count(&history_rb);
            float sum_temp = 0.0f;
            telemetry_data_t sample;

            for (size_t i = 0; i < count; i++) {
                if (rb_get_at(&history_rb, i, &sample)) {
                    sum_temp += sample.temperature;
                }
            }

            float avg_temp = sum_temp / (float)count;
            ESP_LOGI(TAG, "Temp: %.2f C | Avg: %.2f C | Samples: %zu",
                     rx_data.temperature, avg_temp, count);
        }
    }
}

static void sensor_task(void *pvParameters) {
    (void)pvParameters;

    telemetry_data_t data = {
        .temperature = 25.0f,
        .humidity = 60.0f,
        .timestamp_ms = 0
    };

    while (1) {
        // Simulated sensor data until hardware driver is integrated
        data.temperature += 0.1f;
        if (data.temperature >= 30.0f) {
            data.temperature = 25.0f;
        }
        data.timestamp_ms += SENSOR_SAMPLE_PERIOD_MS;

        if (xQueueSend(telemetry_queue, &data, pdMS_TO_TICKS(QUEUE_SEND_TIMEOUT_MS)) != pdPASS) {
            ESP_LOGW(TAG, "Telemetry queue full, dropping sample");
        }

        vTaskDelay(pdMS_TO_TICKS(SENSOR_SAMPLE_PERIOD_MS));
    }
}

void app_main(void) {
    telemetry_queue = xQueueCreate(TELEMETRY_QUEUE_LEN, sizeof(telemetry_data_t));
    if (telemetry_queue == NULL) {
        ESP_LOGE(TAG, "Failed to create telemetry queue");
        return;
    }

    xTaskCreate(sensor_task, "sensor_task", TASK_STACK_SIZE, NULL, TASK_PRIORITY, NULL);
    xTaskCreate(logger_task, "logger_task", TASK_STACK_SIZE, NULL, TASK_PRIORITY, NULL);
}