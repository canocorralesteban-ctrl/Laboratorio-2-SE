/**
 * @subject: Software Embebido
 * @file: hal_timer.h
 * @hardware: ESP32 (PANTHER48)
 * @authors: Esteban Cano, Paulina Cabriales
 * @date: 25/Octubre/2026
 * @descripcion: Prototipos del HAL de timer
 * @brief: Interfaz del timer independiente del hardware (periodo en milisegundos)
 */

#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

/**
 * @brief Inicializa el timer.
 *
 * @return ESP_OK, o el error que regrese el driver.
 */
esp_err_t hal_timer_init(void);
/**
 * @brief Inicia el timer con un periodo en milisegundos.
 *
 * @param period_ms Periodo en milisegundos (no puede ser 0, maximo 4294967 ms
 *                  por el limite de 32 bits del driver en microsegundos).
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si period_ms es 0.
 */
esp_err_t hal_timer_start(uint32_t period_ms);
/**
 * @brief Detiene el timer.
 */
void hal_timer_stop(void);
/**
 * @brief Indica si ya se cumplio el periodo.
 *
 * @return true una vez por cada periodo cumplido, false en caso contrario.
 */
bool hal_timer_expired(void);

#endif
