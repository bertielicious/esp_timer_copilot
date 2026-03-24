#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "ONE_SHOT_TIMER";

// ---------------------------------------------------------
// Timer callback (runs in esp_timer task context)
// ---------------------------------------------------------
static void one_shot_callback(void *arg)
{
    ESP_LOGI(TAG, "One-shot timer fired! arg=%d", arg);
}

void app_main(void)
{
    ESP_LOGI(TAG, "Creating one-shot timer...");

    // -----------------------------------------------------
    // Configure timer
    // -----------------------------------------------------
    const esp_timer_create_args_t timer_args = {
        .callback = &one_shot_callback,
        .arg = (void *)0x1234,     // optional user data
        .dispatch_method = ESP_TIMER_TASK,  // safe default
        .name = "my_one_shot"
    };

    esp_timer_handle_t one_shot_timer;
    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &one_shot_timer));

    // -----------------------------------------------------
    // Start timer (fires once after 2 seconds)
    // -----------------------------------------------------
    int64_t delay_us = 2 * 1000 * 1000;  // 2 seconds
    ESP_LOGI(TAG, "Starting one-shot timer for %lld us...", delay_us);
    ESP_ERROR_CHECK(esp_timer_start_once(one_shot_timer, delay_us));

    // -----------------------------------------------------
    // Main loop (just idle)
    // -----------------------------------------------------
    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}