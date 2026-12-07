/**
 * @subject: Software Embebido
 * @file: main.c
 * @hardware: ESP32 (PANTHER48)
 * @author: Esteban Cano, Paulina Cabriales
 * @date: 03/Diciembre/2026
 * @descripcion: Secuencia de LEDs con encendido, inversion y RGB por timer
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp.h"

#define PERIODO 800

led_t leds[] = {LED_2, LED_4, LED_16, LED_17, LED_5};
rgb_t rgbs[] = {RGB_R, RGB_G, RGB_B};

// Prototipos
void toggle_led(led_t pin);
void toggle_rgb(rgb_t pin);

// Variables globales
bool led_state = false;
bool rgb_state = false;
bool sistema_on = false;

void setup(void) {
    if (bsp_init() != ESP_OK) {
        printf("Error al inicializar el BSP\n");
        return;
    }

    if(bsp_timer_start(PERIODO) != ESP_OK) {
        printf("Error al arrancar el timer");
        return;
    }

}

void app_main(void) {
    setup();

    int i = 0;
    bool sistema_on = false;

    while(1) {

        // Lectura del boton
        if(bsp_btn_pressed(BTN_1)) {

            vTaskDelay(pdMS_TO_TICKS(20));

            if(bsp_btn_pressed(BTN_1)) {
                sistema_on = !sistema_on;

                // Esperar a que se suelte el boton
                while(bsp_btn_pressed(BTN_1)) {
                    vTaskDelay(1);
                }

                vTaskDelay(pdMS_TO_TICKS(20));
            }
        }

        // Barrido de LEDs
        if(bsp_timer_expired() && sistema_on) {

            // Apagar todos los LEDs
            for(int j = 0; j < 5; j++) {
                bsp_led_off(leds[j]);
            }

            for(int j = 0; j < 3; j++) {
                bsp_rgb_set(rgbs[j], false);
            }

            // Encender el LED correspondiente
            if(i < 5) {
                bsp_led_on(leds[i]);
            }
            else {
                bsp_rgb_set(rgbs[i-5], true);
            }

            i++;

            if(i == 8) {
                i = 0;
            }
        }

        // Apagar el sistema
        if(!sistema_on) {

            for(int j = 0; j < 5; j++) {
                bsp_led_off(leds[j]);
            }

            for(int j = 0; j < 3; j++) {
                bsp_rgb_set(rgbs[j], false);
            }

            i = 0;
        }

        vTaskDelay(1);
    }
}

void toggle_led(led_t pin) {
    if(led_state) {
        bsp_led_on(pin);
    }
    else
        bsp_led_off(pin);
}

void toggle_rgb(rgb_t pin) {
        bsp_rgb_set(pin, rgb_state);
}