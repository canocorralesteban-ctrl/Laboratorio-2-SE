/**
 * @subject: Software Embebido
 * @file: driver_timer.c
 * @hardware: ESP32 (PANTHER48)
 * @authors: Esteban Cano, Paulina Cabriales
 * @date: 25/Octubre/2026
 * @descripcion: Implementacion del driver de Timer para la placa Panther48
 * @brief: Implementacion del driver del timer 0 con acceso directo a registros
 */

#include "driver_timer.h"
#include "driver_timer_config.h"

// Divisor 80, cuenta ascendente, autoreload e interrupcion por nivel
esp_err_t driver_timer_init(void) {
    TIMG0_REGS->t0config &= ~TIMER_EN;          // Timer apagado para poder configurar
    TIMG0_REGS->t0config &= ~TIMER_DIVIDER;     // Limpiar el divisor antes de cargarlo
    TIMG0_REGS->t0config &= ~TIMER_EDGE_INT;    // Se usa interrupcion por nivel, no por flanco
    TIMG0_REGS->t0config |= TIMER_DIV_80 | TIMER_AUTORELOAD | TIMER_INCREASE | TIMER_LEVEL_INT;
    return ESP_OK;
}

// Arranca la cuenta y avisa cuando pasen period_us microsegundos
esp_err_t driver_timer_start(uint32_t period_us) {
    if (period_us == 0)
        return ESP_ERR_INVALID_ARG;

    // El contador es de 64 bits y el CPU de 32, por eso se carga en dos mitades
    TIMG0_REGS->t0loadlo = 0;
    TIMG0_REGS->t0loadhi = 0;
    TIMG0_REGS->t0load = 1;             // Cualquier valor fuerza la carga del contador

    TIMG0_REGS->t0alarmlo = period_us;  // 1 tick = 1 us, el periodo cabe en 32 bits
    TIMG0_REGS->t0alarmhi = 0;

    TIMG0_REGS->int_clr = TIMER_T0_INT;                         // Limpiar bandera previa
    TIMG0_REGS->t0config |= TIMER_ALARM_EN | TIMER_EN;          // Habilitar alarma y encender
    return ESP_OK;
}

void driver_timer_stop(void) {
    TIMG0_REGS->t0config &= ~TIMER_EN;
}

// Se consulta por polling; devuelve true una vez por cada periodo
bool driver_timer_expired(void) {
    if (!(TIMG0_REGS->int_raw & TIMER_T0_INT))      // Todavia no se cumple el periodo
        return false;

    TIMG0_REGS->int_clr = TIMER_T0_INT;             // Limpiar la bandera
    TIMG0_REGS->t0config |= TIMER_ALARM_EN;         // Rearmar la alarma (se apaga sola al disparar)
    return true;
}
