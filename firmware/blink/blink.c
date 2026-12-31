// Blinks a light on pin 4, half a second on and half a second off, and says so on the serial port.
//
// On a real board: the long leg of an LED goes to pin 4, and the short leg through a 330 ohm resistor to GND.
#include "../common/registers.h"

#define LED_PIN 4
#define HALF_SECOND_MS 500

static void disable_watchdogs(void)
{
    RTC_WDT_PROTECT = RTC_WDT_KEY;
    RTC_WDT_CONFIG = 0;
    RTC_WDT_PROTECT = 0;
    SUPER_WDT_PROTECT = SUPER_WDT_KEY;
    SUPER_WDT_CONFIG |= SUPER_WDT_AUTO_FEED;
    SUPER_WDT_PROTECT = 0;
    TIMER0_WDT_PROTECT = TIMER0_WDT_KEY;
    TIMER0_WDT_CONFIG = 0;
    TIMER0_WDT_PROTECT = 0;
}

static void print(const char *text)
{
    for (; *text != '\0'; text++) {
        while (UART_TX_WAITING(UART0_STATUS) >= 126) { }
        UART0_FIFO = (uint32_t)*text;
    }
}

static uint32_t ticks(void)
{
    SYSTIMER_UNIT0_OP = SYSTIMER_UPDATE;
    while (!(SYSTIMER_UNIT0_OP & SYSTIMER_VALUE_VALID)) { }
    return SYSTIMER_UNIT0_VALUE_LOW;
}

int main(void)
{
    disable_watchdogs();
    IO_MUX_PIN(LED_PIN) = (IO_MUX_PIN(LED_PIN) & ~IO_MUX_FUNCTION_MASK) | IO_MUX_FUNCTION_GPIO;
    GPIO_ENABLE_SET = 1u << LED_PIN;
    print("blink: light on pin 4\r\n");

    // Each step is timed from the one before, so small delays never add up.
    uint32_t next = ticks();
    for (;;) {
        GPIO_OUT_SET = 1u << LED_PIN;
        print("on\r\n");
        next += HALF_SECOND_MS * SYSTIMER_TICKS_PER_MS;
        while ((int32_t)(ticks() - next) < 0) { }

        GPIO_OUT_CLEAR = 1u << LED_PIN;
        print("off\r\n");
        next += HALF_SECOND_MS * SYSTIMER_TICKS_PER_MS;
        while ((int32_t)(ticks() - next) < 0) { }
    }
}
