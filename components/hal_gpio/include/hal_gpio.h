/**
 * @subject: Software Embebido
 * @file: hal_gpio.h
 * @hardware: ESP32 (PANTHER48)
 * @author: Esteban Cano, Paulina Cabriales
 * @date: 22/Octubre/2026
 * @descripcion: Prototipos del HAL de gpio
 */

#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef enum {HAL_INPUT, HAL_OUTPUT} hal_mode_t;
typedef enum {HAL_NONE_PULL, HAL_PULL_UP, HAL_PULL_DOWN} hal_pull_t;

/**
 * @brief Inicializa un pin como entrada o salida.
 *
 * Pasa el modo y el pull del HAL a las funciones del driver.
 *
 * @param pin Numero de pin.
 * @param mode HAL_INPUT o HAL_OUTPUT.
 * @param pull Resistencia interna.
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si el pin o el modo no son validos.
 */
esp_err_t hal_gpio_init(uint8_t pin, hal_mode_t mode, hal_pull_t pull);


/**
 * @brief Lee el nivel de un pin.
 *
 * @param pin Numero de pin.
 * @return true si esta en alto, false si esta en bajo.
 */
bool hal_gpio_read(uint8_t pin);


/**
 * @brief Escribe un nivel en un pin de salida.
 *
 * @param pin Numero de pin.
 * @param state true = alto, false = bajo.
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si el pin no puede ser salida.
 */
esp_err_t hal_gpio_write(uint8_t pin, bool state);

#endif