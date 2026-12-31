// The ESP32-C3 registers these programs use.
// Addresses and bits come from Espressif's own headers: components/soc/esp32c3/register/soc in ESP-IDF.
#pragma once
#include <stdint.h>

#define REG(address) (*(volatile uint32_t *)(address))

// Pins. Writing a 1 to a SET or CLEAR register changes only that pin.
#define GPIO_OUT_SET REG(0x60004008)
#define GPIO_OUT_CLEAR REG(0x6000400C)
#define GPIO_ENABLE_SET REG(0x60004024)

// What each pin is wired to inside the chip. Pins 4 to 7 start out as JTAG, not as GPIO.
#define IO_MUX_PIN(pin) REG(0x60009004 + 4 * (pin))
#define IO_MUX_FUNCTION_MASK (7u << 12)
#define IO_MUX_FUNCTION_GPIO (1u << 12)

// Serial port 0, which the chip's own startup code has already set to 115200 baud.
#define UART0_FIFO REG(0x60000000)
#define UART0_STATUS REG(0x6000001C)
#define UART_TX_WAITING(status) (((status) >> 16) & 0x3FF)

// The system timer. It counts at 16 MHz, however fast the processor runs.
#define SYSTIMER_UNIT0_OP REG(0x60023004)
#define SYSTIMER_UNIT0_VALUE_LOW REG(0x60023044)
#define SYSTIMER_UPDATE (1u << 30)
#define SYSTIMER_VALUE_VALID (1u << 29)
#define SYSTIMER_TICKS_PER_MS 16000u

// Watchdogs restart the chip when a program stops checking in. Each has a key that unlocks it.
#define RTC_WDT_CONFIG REG(0x60008090)
#define RTC_WDT_PROTECT REG(0x600080A8)
#define RTC_WDT_KEY 0x50D83AA1u
#define SUPER_WDT_CONFIG REG(0x600080AC)
#define SUPER_WDT_PROTECT REG(0x600080B0)
#define SUPER_WDT_KEY 0x8F1D312Au
#define SUPER_WDT_AUTO_FEED (1u << 31)
#define TIMER0_WDT_CONFIG REG(0x6001F048)
#define TIMER0_WDT_PROTECT REG(0x6001F064)
#define TIMER0_WDT_KEY 0x50D83AA1u
