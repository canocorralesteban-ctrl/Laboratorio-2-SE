/**
 * @subject: Software Embebido
 * @file: bsp.h
 * @hardware: ESP32 (PANTHER48)
 * @author: Esteban Cano, Paulina Cabriales
 * @date: 22/Octubre/2026
 * @descripcion: BSP de la placa Panther48
 * @brief: Interfaz del BSP
 */

#ifndef BSP_H
#define BSP_H

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

// Pines de los leds
typedef enum {
    LED_2  = 2,
    LED_4  = 4,
    LED_5  = 5,    
    LED_16 = 16,
    LED_17 = 17
} led_t;

// Pines de los leds rgb
typedef enum {
    RGB_R = 14,
    RGB_G = 13,
    RGB_B = 12
} rgb_t;

// Pines de los botones
typedef enum {
    BTN_1 = 18,
    BTN_2 = 19
} button_t;

// Prototipo de las funciones del bsp

/**
 * @brief Inicializa LEDs, RGB, botones y timer de la Panther.
 *
 * Deja los LEDs y el RGB apagados y los botones con pull up.
 *
 * @return ESP_OK, o ESP_FAIL si algun pin no se pudo inicializar.
 */
esp_err_t bsp_init(void);


/**
 * @brief Enciende un LED.
 *
 * @param led LED a encender.
 */
void bsp_led_on(led_t led);


/**
 * @brief Apaga un LED.
 *
 * @param led LED a apagar.
 */
void bsp_led_off(led_t led);


/**
 * @brief Enciende o apaga un color del LED RGB.
 *
 * Cambia la logica de negativa a positvia para el usuario
 *
 * @param rgb Color: RGB_R, RGB_G o RGB_B.
 * @param state true = encendido, false = apagado.
 */
void bsp_rgb_set(rgb_t rgb, bool state);


/**
 * @brief Indica si un boton esta presionado.
 *
 * @param btn Boton a leer.
 * @return true si esta presionado, false si no.
 */
bool bsp_btn_pressed(button_t btn);


/**
 * @brief Arranca el timer con un periodo en milisegundos.
 *
 * @param period_ms Periodo en milisegundos (no puede ser 0).
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si period_ms es 0.
 */
esp_err_t bsp_timer_start(uint32_t period_ms);


/**
 * @brief Detiene el timer.
 */
void bsp_timer_stop(void);


/**
 * @brief Indica si ya se cumplio el periodo del timer.
 *
 * @return true una vez por cada periodo cumplido, false en caso contrario.
 */
bool bsp_timer_expired(void);

#endif