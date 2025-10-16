#include <stdio.h>
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "rom/ets_sys.h"

#define IN1 9
#define IN2 10
#define IN3 12
#define IN4 13

void step_sequence(int step)
{
    const int seq[4][4] = {{1, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 1}, {1, 0, 0, 1}};
    gpio_set_level(IN1, seq[step][0]);
    gpio_set_level(IN2, seq[step][1]);
    gpio_set_level(IN3, seq[step][2]);
    gpio_set_level(IN4, seq[step][3]);
}

void app_main()
{
    gpio_config_t io_conf = {.mode = GPIO_MODE_OUTPUT,
                             .pin_bit_mask =
                                 (1ULL << IN1) | (1ULL << IN2) | (1ULL << IN3) | (1ULL << IN4)};
    gpio_config(&io_conf);

    ledc_timer_config_t ledc_timer = {.speed_mode = LEDC_LOW_SPEED_MODE,
                                      .timer_num = LEDC_TIMER_0,
                                      .freq_hz = 40000,
                                      .duty_resolution = LEDC_TIMER_8_BIT};
    ledc_timer_config(&ledc_timer);

    while (1)
    {
        for (int i = 0; i < 4; i++)
        {
            step_sequence(i);
            ets_delay_us(3 * 1000); // step speed
        }
    }
}
