
# Laboratorio 2 - Software Embebido

## Descripción

Implementación de un sistema de control de LEDs mediante una arquitectura de software por capas en un microcontrolador ESP32, utilizando la tarjeta de desarrollo PANTHER48 y el entorno ESP-IDF.

El programa realiza un barrido secuencial de cinco LEDs individuales y los tres canales de un LED RGB, utilizando un temporizador de hardware y un botón para habilitar o deshabilitar el sistema mediante polling.

## Objetivos

- Implementar una arquitectura de software por capas.
- Controlar periféricos mediante registros del microcontrolador.
- Desarrollar y utilizar drivers de GPIO y temporización.
- Implementar una capa de abstracción de hardware (HAL).
- Implementar un Board Support Package (BSP).
- Realizar el control de un sistema mediante polling.

## Hardware utilizado

- ESP32 - PANTHER48.
- Cinco LEDs individuales.
- LED RGB.
- Botón pulsador.
- Temporizador interno del ESP32.
<img src="https://github.com/user-attachments/assets/82c9603c-c586-43d3-aaa8-f1b161496ae1" alt="Panther48" width="300">

## Herramientas de desarrollo

- Lenguaje C.
- ESP-IDF.
- FreeRTOS.
- Visual Studio Code.
- Git y GitHub.
- CMake.

## Arquitectura del software

El proyecto se divide en cuatro capas principales:

| Capa | Función |
|---|---|
| Aplicación | Implementa la lógica y el comportamiento del sistema. |
| BSP | Proporciona funciones específicas de la tarjeta PANTHER48. |
| HAL | Proporciona una interfaz de abstracción del hardware. |
| Drivers | Realiza el acceso y la configuración de los registros del microcontrolador. |

La comunicación entre las capas sigue la siguiente estructura:

```mermaid
graph TD
    A[Aplicación] --> B[BSP]
    B --> C[HAL]
    C --> D[Drivers]
    D --> E[Hardware ESP32]
```

Esta organización permite separar la lógica de la aplicación del acceso directo al hardware, facilitando el mantenimiento, la reutilización y la portabilidad del código.

## Funcionamiento

Al inicializar el sistema, todos los LEDs permanecen apagados.

Al presionar el botón, se habilita un barrido secuencial con el siguiente orden:

1. LED_2
2. LED_4
3. LED_16
4. LED_17
5. LED_5
6. RGB_R
7. RGB_G
8. RGB_B

Una vez finalizada la secuencia, el barrido comienza nuevamente desde el primer LED.

Al presionar el botón por segunda vez, el sistema se deshabilita, todos los LEDs se apagan y el contador de la secuencia se reinicia.

## Temporización

La secuencia se controla mediante un temporizador de hardware. La aplicación consulta periódicamente su bandera de expiración para determinar cuándo debe avanzar al siguiente LED.

El periodo del barrido se configura mediante la constante `PERIODO`.

## Lectura del botón

El botón se consulta mediante polling, sin utilizar interrupciones.

Se implementa un mecanismo de antirrebote por software de aproximadamente 20 ms y una espera de liberación del botón para evitar múltiples cambios de estado durante una misma pulsación.

## Compilación y ejecución

Clonar el repositorio:

```bash
git clone https://github.com/canocorralesteban-ctrl/Laboratorio-2-SE.git
cd Laboratorio-2-SE
```

Con el entorno ESP-IDF configurado, seleccionar el microcontrolador:

```bash
idf.py set-target esp32
```

Compilar el proyecto:

```bash
idf.py build
```

Programar el microcontrolador y abrir el monitor serial:

```bash
idf.py flash monitor
```

## Autores

- Esteban Cano Corral
- Paulina Cabriales

## Información académica

- Instituto Tecnológico de Chihuahua
- Ingeniería Electrónica
- Materia: Software Embebido
- Diciembre de 2026
