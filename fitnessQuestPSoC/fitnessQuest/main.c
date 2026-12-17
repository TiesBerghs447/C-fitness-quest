#include "cyhal.h"
#include "cybsp.h"
#include "cy_retarget_io.h"
#include <string.h>
#include <stdlib.h>

typedef enum { LED_IDLE, LED_REST, LED_DONE, LED_LEVELUP, LED_ACHIEVEMENT } led_mode_t;

static led_mode_t mode = LED_IDLE;
static uint32_t t = 0;        // ms sinds het patroon startte
static uint32_t restMs = 0;

// Een regel van de PC (zonder newline) omzetten naar een LED-patroon
static void handle(const char *line)
{
    if (strncmp(line, "REST ", 5) == 0)     { restMs = (uint32_t)atoi(line + 5) * 1000; mode = LED_REST; }
    else if (strcmp(line, "REST_DONE") == 0) { mode = LED_DONE; }
    else if (strcmp(line, "LEVELUP") == 0)   { mode = LED_LEVELUP; }
    else if (strcmp(line, "ACHIEVEMENT") == 0) { mode = LED_ACHIEVEMENT; }
    else return;
    t = 0;
}

// Geeft true als de LED op dit moment aan moet staan
static bool ledOn(void)
{
    switch (mode) {
    case LED_REST:        // langzaam knipperen tot de rusttijd om is
        if (t >= restMs) { mode = LED_DONE; t = 0; return true; }
        return (t / 500) % 2 == 0;
    case LED_DONE:        // 5x snel knipperen
        if (t >= 1000) { mode = LED_IDLE; return false; }
        return (t / 100) % 2 == 0;
    case LED_LEVELUP:     // 1,5 s aan
        if (t >= 1500) { mode = LED_IDLE; return false; }
        return true;
    case LED_ACHIEVEMENT: // twee korte pulsen
        if (t >= 600) { mode = LED_IDLE; return false; }
        return (t < 200) || (t >= 400);
    default:
        return false;
    }
}

int main(void)
{
    cybsp_init();
    __enable_irq();
	cy_rslt_t result = cy_retarget_io_init(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX, CY_RETARGET_IO_BAUDRATE);
	if (result != CY_RSLT_SUCCESS) { CY_ASSERT(0); }
    cyhal_gpio_init(CYBSP_USER_LED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, CYBSP_LED_STATE_OFF);
	for (int i = 0; i < 3; i++) {
	    cyhal_gpio_write(CYBSP_USER_LED, CYBSP_LED_STATE_ON);  cyhal_system_delay_ms(200);
	    cyhal_gpio_write(CYBSP_USER_LED, CYBSP_LED_STATE_OFF); cyhal_system_delay_ms(200);
	}
    char line[32];
    uint32_t len = 0;

    for (;;) {
        while (cyhal_uart_readable(&cy_retarget_io_uart_obj) > 0) {
            uint8_t c;
            if (cyhal_uart_getc(&cy_retarget_io_uart_obj, &c, 1) != CY_RSLT_SUCCESS) break;
            if (c == '\n') { line[len] = 0; handle(line); len = 0; }
            else if (c != '\r' && len < sizeof(line) - 1) line[len++] = (char)c;
        }
        cyhal_gpio_write(CYBSP_USER_LED, ledOn() ? CYBSP_LED_STATE_ON : CYBSP_LED_STATE_OFF);
        cyhal_system_delay_ms(1);
        t++;
    }
}