# STM32F411 – Bare-Metal Button and LED Control

![Platform](https://img.shields.io/badge/Platform-STM32F411-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![Architecture](https://img.shields.io/badge/Architecture-ARM%20Cortex--M4-green)
![Programming](https://img.shields.io/badge/Programming-Bare--Metal-red)

## Overview

This project demonstrates **bare-metal GPIO programming** on the STM32F411 microcontroller using direct register-level programming in Embedded C.

A push button connected to GPIOA Pin 0 (PA0) is used as an input, while an LED connected to GPIOD Pin 12 (PD12) is controlled as an output.

The program continuously monitors the button state and controls the LED accordingly without using HAL libraries.

## Hardware Requirements

- STM32F411 Discovery Board
- USB programming/debugging connection
- Push button (PA0)
- LED (PD12 – onboard LED, depending on board configuration)

## Pin Configuration

| Peripheral | GPIO Pin | Configuration |
|---|---|---|
| Push Button | PA0 | Digital Input |
| LED | PD12 | Digital Output |

## Working Principle

1. Enable GPIOA and GPIOD peripheral clocks through the RCC register.
2. Configure PA0 as a digital input.
3. Enable the internal pull-down resistor on PA0.
4. Configure PD12 as a general-purpose output.
5. Continuously monitor the PA0 input state using the Input Data Register (IDR).
6. When the button is pressed, set PD12 using the Bit Set Reset Register (BSRR).
7. When the button is released, reset PD12 using BSRR.

## Registers Used

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enables GPIO peripheral clocks |
| GPIOA_MODER | Configures PA0 as input |
| GPIOA_PUPDR | Configures PA0 pull-down |
| GPIOA_IDR | Reads push-button state |
| GPIOD_MODER | Configures PD12 as output |
| GPIOD_BSRR | Sets and resets the LED output |

## Key Concepts Learned

- STM32F411 register-level programming
- ARM Cortex-M4 memory-mapped peripherals
- RCC peripheral clock configuration
- GPIO input and output configuration
- GPIO pull-up and pull-down resistors
- Digital input polling
- Atomic GPIO operations using BSRR
- Bitwise operations in Embedded C
- `volatile` register access

## Code Explanation

### 1. Peripheral Clock Enable

```c
RCC_AHB1ENR |= (1U << 0) | (1U << 3);
```

Enables the GPIOA and GPIOD peripheral clocks.

### 2. Button Configuration

```c
GPIOA_MODER &= ~(3U << 0);
GPIOA_PUPDR &= ~(3U << 0);
GPIOA_PUPDR |= (2U << 0);
```

Configures PA0 as an input with an internal pull-down resistor.

### 3. LED Configuration

```c
GPIOD_MODER &= ~(3U << 24);
GPIOD_MODER |= (1U << 24);
```

Configures PD12 as a general-purpose output.

### 4. Button Detection and LED Control

```c
if (GPIOA_IDR & (1U << 0))
{
    GPIOD_BSRR = (1U << 12);
}
else
{
    GPIOD_BSRR = (1U << 28);
}
```

Reads the button state and controls the LED using atomic set/reset operations.

## Project Structure

```text
STM32F411-Button-LED-Control/
│
├── README.md
├── main.c
└── LICENSE
```

## Learning Outcome

This project helped me understand how STM32 peripherals operate at the hardware register level and how to control GPIO pins without relying on high-level hardware abstraction libraries.

It is part of my journey toward mastering **Embedded C, STM32 Microcontrollers, Bare-Metal Programming, and Embedded Systems Development.**

## Author

**Hariharan B**

- GitHub: [hariharan07-uv](https://github.com/hariharan07-uv)
- LinkedIn: [Hariharan Balakrishnan](https://www.linkedin.com/in/hariharan-balakrishnan-401a66329/)

---

*Learning Embedded Systems one register at a time.*
