#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOA_BASE      0x40020000UL
#define GPIOD_BASE      0x40020C00UL

// RCC AHB1 peripheral clock enable register
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))

// GPIOA registers (Button on PA0)
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_PUPDR     (*(volatile uint32_t *)(GPIOA_BASE + 0x0C))
#define GPIOA_IDR       (*(volatile uint32_t *)(GPIOA_BASE + 0x10))

// GPIOD registers (LED on PD12)
#define GPIOD_MODER     (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_BSRR      (*(volatile uint32_t *)(GPIOD_BASE + 0x18))

int main(void) {
    // 1. Enable clocks for GPIOA (Bit 0) and GPIOD (Bit 3)
    RCC_AHB1ENR |= (1U << 0) | (1U << 3);

    // 2. Configure PA0 as Input (Bits 1:0 = 00)
    GPIOA_MODER &= ~(3U << (0 * 2));

    // Optional: Enable internal Pull-Down on PA0 (Bits 1:0 = 10)
    // (The F411-DISCO has an external pull-down on PA0, so this reinforces a clean LOW when unpressed)
    GPIOA_PUPDR &= ~(3U << (0 * 2));
    GPIOA_PUPDR |=  (2U << (0 * 2));

    // 3. Configure PD12 as General Purpose Output (Bits 25:24 = 01)
    GPIOD_MODER &= ~(3U << (12 * 2));
    GPIOD_MODER |=  (1U << (12 * 2));

    // 4. Poll PA0 and drive PD12 atomically using BSRR
    for (;;) {
        if (GPIOA_IDR & (1U << 0)) {
            // Button pressed (PA0 is HIGH) -> Set PD12 (Bit 12)
            GPIOD_BSRR = (1U << 12);
        } else {
            // Button released (PA0 is LOW) -> Reset PD12 (Bit 12 + 16 = 28)
            GPIOD_BSRR = (1U << (12 + 16));
        }
    }
}
