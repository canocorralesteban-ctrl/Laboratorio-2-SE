/**
 * @subject: Software Embebido
 * @file: driver_timer_config.h
 * @hardware: ESP32 (PANTHER48)
 * @authors: Esteban Cano, Paulina Cabriales
 * @date: 25/Octubre/2026
 * @descripcion: Mapeo de registros de Timer con estructura
 * @brief: Registros y mascaras del timer 0 del Timer Group 0
 */

#ifndef DRIVER_TIMER_CONFIG_H
#define DRIVER_TIMER_CONFIG_H

#include <stdint.h>

/**
 * @brief Mapa de registros del Timer Group (timer 0 y registros de interrupcion).
 */
typedef struct {
    volatile uint32_t t0config;       // Configuracion y control del timer 0
    volatile uint32_t t0lo;           // Contador, 32 bits bajos
    volatile uint32_t t0hi;           // Contador, 32 bits altos
    volatile uint32_t t0update;       // Escribir cualquier valor captura el contador en t0lo/t0hi
    volatile uint32_t t0alarmlo;      // Valor de alarma, 32 bits bajos
    volatile uint32_t t0alarmhi;      // Valor de alarma, 32 bits altos
    volatile uint32_t t0loadlo;       // Valor de recarga, 32 bits bajos
    volatile uint32_t t0loadhi;       // Valor de recarga, 32 bits altos
    volatile uint32_t t0load;         // Escribir cualquier valor fuerza la recarga del contador
    volatile uint32_t reserved[29];   // Registros no usados por este driver (timer 1, watchdog, etc.)
    volatile uint32_t int_ena;        // Habilitacion de interrupciones
    volatile uint32_t int_raw;        // Banderas de interrupcion (sin enmascarar)
    volatile uint32_t int_st;         // Banderas de interrupcion (enmascaradas)
    volatile uint32_t int_clr;        // Escribir 1 limpia la bandera
} timer_regs_t;

#define TIMG0_BASE  0x3FF5F000                      // Direccion base del Timer Group 0
#define TIMG0_REGS  ((timer_regs_t *)TIMG0_BASE)    // Acceso a los registros como estructura

// Mascaras de t0config
#define TIMER_ALARM_EN    (1UL<<10)       // habilita la alarma (se apaga sola al disparar)
#define TIMER_LEVEL_INT   (1UL<<11)       // Interrupcion por nivel
#define TIMER_EDGE_INT    (1UL<<12)       // Interrupcion por flanco
#define TIMER_DIVIDER     (0xFFFFUL<<13)  // Limpia los bits del divisor para poder cargar
#define TIMER_DIV_80      (80UL<<13)      // 80 MHz / 80 = 1 MHz, 1 tick = 1 us
#define TIMER_AUTORELOAD  (1UL<<29)       // Autoreload: al llegar a la alarma vuelve a cargar el valor inicial
#define TIMER_INCREASE    (1UL<<30)       // cuenta hacia arriba
#define TIMER_EN          (1UL<<31)       // Enciende el timer

// Bit del timer 0 en int_raw e int_clr
#define TIMER_T0_INT      (1UL<<0)

#endif
