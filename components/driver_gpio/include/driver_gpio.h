/**
 * @subject: Software Embebido
 * @file: driver_gpio.h
 * @hardware: ESP32 (PANTHER48)
 * @author: Esteban Cano, Paulina Cabriales
 * @date: 22/Octubre/2026
 * @descripcion: Prototipos de las funciones del driver
 */

#ifndef  DRIVER_GPIO_H
#define  DRIVER_GPIO_H

// Incluir librerias
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

// Enumeraciones
typedef enum {DRIVER_NONE_PULL, DRIVER_PULL_UP, DRIVER_PULL_DOWN}driver_pull_t;

// Definiciones
/**
 * @brief Configura un pin como salida.
 *
 * Lo pone en modo GPIO y lo habilita como salida.
 *
 * @param num Numero de pin (no puede ser 34 a 39)
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si el pin no puede ser salida.
 */
esp_err_t gpio_output(uint8_t num);


/**
 * @brief Configura un pin como entrada.
 *
 * @param num Numero de pin.
 * @param pull Resistencia interna: pull none, pull up o pull down.
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si el pin no es valido
 *        
 */
esp_err_t gpio_input(uint8_t num, driver_pull_t pull);


/**
 * @brief Escribe la salida en un pin.
 *
 * @param num Numero de pin.
 * @param state true = alto, false = bajo.
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si el pin no puede ser salida.
 */

esp_err_t gpio_write(uint8_t num, bool state);

/**
 * @brief Lee el nivel de un pin.
 *
 * @param num Numero de pin.
 * @return true si esta en alto, false si esta en bajo o el pin no es valido.
 */
bool gpio_read(uint8_t num);

#endif