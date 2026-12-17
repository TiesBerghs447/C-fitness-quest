// Fitness Quest firmware voor PSoC 6 (CY8CKIT-062-WiFi-BT) met TFT-shield (CY8CKIT-028-TFT).
// De PC-app stuurt via UART (115200 baud) één tekstregel per commando:
//   REST n          rusttimer van n seconden starten (LED knippert langzaam, scherm telt af)
//   REST_DONE       rust is klaar (LED knippert 5x snel)
//   LEVELUP         LED brandt 1,5 s en het scherm toont "LEVEL UP!"
//   ACHIEVEMENT     twee korte pulsen en "ACHIEVEMENT!" op het scherm
//   STATS d v       duur (hh:mm:ss) en totaal volume in kg, bijvoorbeeld "STATS 00:23:41 4200"

#include "cyhal.h"
#include "cybsp.h"
#include "cy_retarget_io.h"
#include "cy8ckit_028_tft.h"
#include "GUI.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { LED_IDLE, LED_REST, LED_DONE, LED_LEVELUP, LED_ACHIEVEMENT } led_mode_t;

static led_mode_t mode = LED_IDLE;
static uint32_t t = 0;            // ms sinds het LED-patroon startte
static uint32_t restMs = 0;       // lengte van de huidige rust
static bool restFinished = false; // true na de rust, tot de volgende rust begint

static char duration[16] = "00:00:00";
static long volumeKg = 0;
static char message[24] = "";
static uint32_t messageMs = 0;    // hoe lang de melding nog blijft staan

static bool statsDirty = true;    // scherm moet duur en volume opnieuw tekenen
static bool messageDirty = true;
static int shownRest = -2;        // laatst getekende rustwaarde (-2 = nog niets getekend)

// ---------- scherm (240 x 320) ----------

static void drawStatic(void)
{
    GUI_SetBkColor(GUI_BLACK);
    GUI_Clear();
    GUI_SetTextMode(GUI_TM_TRANS);

    // Kopbalk
    GUI_SetColor(GUI_DARKCYAN);
    GUI_FillRect(0, 0, 239, 39);
    GUI_SetColor(GUI_WHITE);
    GUI_SetFont(&GUI_Font24B_ASCII);
    GUI_DispStringHCenterAt("FITNESS QUEST", 120, 8);

    // Vaste labels
    GUI_SetColor(GUI_GRAY);
    GUI_SetFont(&GUI_Font16_ASCII);
    GUI_DispStringAt("DUUR", 12, 52);
    GUI_DispStringAt("VOLUME", 12, 118);
    GUI_DispStringAt("RUST", 12, 184);

    // Scheidingslijnen
    GUI_SetColor(GUI_DARKGRAY);
    GUI_DrawHLine(110, 12, 227);
    GUI_DrawHLine(176, 12, 227);
    GUI_DrawHLine(266, 12, 227);
}

// Tekst tekenen met achtergrondkleur (GUI_TM_NORMAL): de oude tekens worden in één keer
// overschreven, zonder het veld eerst leeg te maken. Daardoor flikkert het scherm niet.
static void drawText(const char *text, int x, int y, GUI_COLOR color, const GUI_FONT *font)
{
    GUI_SetTextMode(GUI_TM_NORMAL);
    GUI_SetBkColor(GUI_BLACK);
    GUI_SetColor(color);
    GUI_SetFont(font);
    GUI_DispStringAt(text, x, y);
    GUI_DispCEOL();   // rest van de regel wissen als de nieuwe tekst korter is
}

static char shownDuration[16] = "";
static long shownVolume = -1;

// Alleen het veld dat echt veranderd is opnieuw tekenen
static void drawStats(void)
{
    char buf[24];

    if (strcmp(duration, shownDuration) != 0)
    {
        drawText(duration, 12, 70, GUI_WHITE, &GUI_Font32B_ASCII);
        strcpy(shownDuration, duration);
    }

    if (volumeKg != shownVolume)
    {
        snprintf(buf, sizeof(buf), "%ld kg", volumeKg);
        drawText(buf, 12, 136, GUI_WHITE, &GUI_Font32B_ASCII);
        shownVolume = volumeKg;
    }
}

// left: seconden rust over, 0 = klaar, -1 = geen rust bezig
static void drawRest(int left)
{
    char buf[16];

    if (left < 0)
    {
        drawText("--:--", 12, 202, GUI_GRAY, &GUI_Font32B_ASCII);
    }
    else if (left == 0)
    {
        drawText("KLAAR!", 12, 202, GUI_GREEN, &GUI_Font32B_ASCII);
    }
    else
    {
        snprintf(buf, sizeof(buf), "%02d:%02d", left / 60, left % 60);
        drawText(buf, 12, 202, GUI_YELLOW, &GUI_Font32B_ASCII);
    }
}

// Voortgangsbalk binnenin 212 px breed. Alleen het gele en het zwarte deel worden getekend,
// nooit het hele vak gewist, zodat de balk vloeiend leegloopt.
static int shownBarWidth = -1;

static void drawRestBar(void)
{
    int w = 0;
    if (mode == LED_REST && restMs > 0 && t < restMs)
    {
        w = (int)((212UL * (restMs - t)) / restMs);
    }
    if (w == shownBarWidth) return;

    if (shownBarWidth < 0)
    {
        GUI_SetColor(GUI_DARKGRAY);
        GUI_DrawRect(12, 244, 227, 256);
    }
    if (w > 0)
    {
        GUI_SetColor(GUI_YELLOW);
        GUI_FillRect(14, 246, 14 + w - 1, 254);
    }
    if (w < 212)
    {
        GUI_SetColor(GUI_BLACK);
        GUI_FillRect(14 + w, 246, 225, 254);
    }
    shownBarWidth = w;
}

static void drawMessage(void)
{
    GUI_SetTextMode(GUI_TM_NORMAL);
    GUI_SetBkColor(GUI_BLACK);
    GUI_ClearRect(0, 272, 239, 319);
    if (message[0] != '\0')
    {
        GUI_SetColor(GUI_ORANGE);
        GUI_SetFont(&GUI_Font24B_ASCII);
        GUI_DispStringHCenterAt(message, 120, 284);
    }
}

static void showMessage(const char *text)
{
    strncpy(message, text, sizeof(message) - 1);
    message[sizeof(message) - 1] = '\0';
    messageMs = 3000;
    messageDirty = true;
}

// ---------- commando's ----------

// Een regel van de PC (zonder newline) verwerken
static void handle(const char *line)
{
    if (strncmp(line, "STATS ", 6) == 0)
    {
        char d[16];
        long v;
        if (sscanf(line + 6, "%15s %ld", d, &v) == 2)
        {
            strcpy(duration, d);
            volumeKg = v;
            statsDirty = true;
        }
        return;   // STATS verandert het LED-patroon niet
    }

    if (strncmp(line, "REST ", 5) == 0)          { restMs = (uint32_t)atoi(line + 5) * 1000; restFinished = false; mode = LED_REST; }
    else if (strcmp(line, "REST_DONE") == 0)     { restFinished = true; mode = LED_DONE; }
    else if (strcmp(line, "LEVELUP") == 0)       { mode = LED_LEVELUP; showMessage("LEVEL UP!"); }
    else if (strcmp(line, "ACHIEVEMENT") == 0)   { mode = LED_ACHIEVEMENT; showMessage("ACHIEVEMENT!"); }
    else return;
    t = 0;
}

// Geeft true als de LED op dit moment aan moet staan
static bool ledOn(void)
{
    switch (mode) {
    case LED_REST:        // langzaam knipperen tot de rusttijd om is
        if (t >= restMs) { mode = LED_DONE; restFinished = true; t = 0; return true; }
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

// Seconden rust over voor het scherm: 0 = klaar, -1 = geen rust
static int restLeft(void)
{
    if (mode == LED_REST) return (int)((restMs - t + 999) / 1000);
    if (restFinished) return 0;
    return -1;
}

int main(void)
{
    cy_rslt_t result = cybsp_init();
    CY_ASSERT(result == CY_RSLT_SUCCESS);
    __enable_irq();

    result = cy_retarget_io_init(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX, CY_RETARGET_IO_BAUDRATE);
    if (result != CY_RSLT_SUCCESS) { CY_ASSERT(0); }

    cyhal_gpio_init(CYBSP_USER_LED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, CYBSP_LED_STATE_OFF);

    // TFT-shield starten (zelfde aanroep als in je schaakproject)
    result = cy8ckit_028_tft_init(NULL, NULL, NULL, NULL);
    CY_ASSERT(result == CY_RSLT_SUCCESS);
    GUI_Init();
    drawStatic();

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

        // Alleen tekenen wat veranderd is, anders flikkert het scherm
        int left = restLeft();
        if (left != shownRest) { drawRest(left); shownRest = left; }
        drawRestBar();
        if (statsDirty)        { drawStats(); statsDirty = false; }
        if (messageDirty)      { drawMessage(); messageDirty = false; }

        if (messageMs > 0 && --messageMs == 0) { message[0] = '\0'; messageDirty = true; }

        cyhal_system_delay_ms(1);
        t++;
    }
}
