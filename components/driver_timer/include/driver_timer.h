/**
 * @subject: Software Embebido
 * @file: driver_timer.h
 * @hardware: ESP32 (PANTHER48)
 * @authors: Esteban Cano, Paulina Cabriales
 * @date: 25/Octubre/2026
 * @descripcion: Prototipos de las funciones del driver Timer
 * @brief: Prototipos del driver del timer 0 (periodo en microsegundos)
 */

#ifndef DRIVER_TIMER_H
#define DRIVER_TIMER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

/**
 * @brief Configura el timer 0 y lo deja apagado.
 *
 * Divisor de 80 (1 tick = 1 us), cuenta ascendente y autoreload.
 * El fin de periodo se consulta con driver_timer_expired()
 *
 * @return ESP_OK
 */
esp_err_t driver_timer_init(void);
/**
 * @brief Inicia la cuenta desde cero y programa la alarma.
 *
 * @param period_us Periodo en microsegundos (no puede ser 0).
 * @return ESP_OK, o ESP_ERR_INVALID_ARG si period_us es 0.
 */
esp_err_t driver_timer_start(uint32_t period_us);
/**
 * @brief Detiene la cuenta del timer.
 */
void driver_timer_stop(void);
/**
 * @brief Indica si ya se cumplio el periodo.
 *
 * Al detectarlo limpia la bandera y rearma la alarma para el siguiente periodo.
 s*
 * @return true una vez por cada periodo cumplido, false en caso contrario.
 */
bool driver_timer_expired(void);

#endif
