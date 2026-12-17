// Fitness Quest firmware voor PSoC 6 (CY8CKIT-062-WiFi-BT) met TFT-shield (CY8CKIT-028-TFT).
// De PC-app stuurt via UART (115200 baud) één tekstregel per commando:
//   SCREEN LOGIN           scherm "Inloggen" met een draaiend laadsymbool
//   WELCOME lvl naam       welkomstscherm, bijvoorbeeld "WELCOME 3 Ties"
//   SCREEN WORKOUT         workoutscherm met duur, volume en rusttimer
//   ACHCLEAR               lijst met bijna-gehaalde achievements leegmaken
//   ACHITEM nu doel naam   één achievement toevoegen, bijvoorbeeld "ACHITEM 8 10 10 workouts"
//   SCREEN ACHIEVEMENTS    de bijna-gehaalde achievements tonen
//   REST n / REST_DONE     rusttimer starten / klaar (LED en workoutscherm)
//   LEVELUP / ACHIEVEMENT  LED-patroon en een melding onderaan het scherm
//   STATS duur volume      bijvoorbeeld "STATS 00:23:41 4200"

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
typedef enum { SCREEN_LOGIN, SCREEN_WELCOME, SCREEN_WORKOUT, SCREEN_ACHIEVEMENTS } screen_t;

#define MAX_ITEMS 3
#define OFFLINE_AFTER_MS 5000   // zo lang geen bericht van de app = app is niet gestart

typedef struct
{
    char name[24];
    int current;
    int target;
} ach_item_t;

// ---------- toestand ----------

static led_mode_t mode = LED_IDLE;
static uint32_t t = 0;            // ms sinds het LED-patroon startte
static uint32_t restMs = 0;       // lengte van de huidige rust
static bool restFinished = false; // true na de rust, tot de volgende rust begint

static screen_t screen = SCREEN_LOGIN;  // scherm dat de app wil (blijft bijgehouden, ook offline)
static bool appOnline = false;           // false tot de app iets stuurt (PING of een ander commando)
static uint32_t silentMs = 0;            // ms sinds het laatste bericht van de app
static int offlineDots = 0;
static uint32_t offlineMs = 0;
static bool screenDirty = true;   // hele scherm opnieuw opbouwen

static char userName[24] = "";
static int userLevel = 1;

static char duration[16] = "00:00:00";
static long volumeKg = 0;

static ach_item_t items[MAX_ITEMS];
static int itemCount = 0;

static char message[24] = "";
static uint32_t messageMs = 0;    // hoe lang de melding nog blijft staan
static bool messageDirty = true;

// Wat er nu op het workoutscherm staat, zodat we alleen wijzigingen tekenen
static char shownDuration[16] = "";
static long shownVolume = -1;
static int shownRest = -2;
static int shownBarWidth = -1;

// Laadsymbool
static int spinnerStep = 0;
static uint32_t spinnerMs = 0;

// ---------- tekenhulpjes (scherm 240 x 320) ----------

// Tekst met achtergrondkleur (GUI_TM_NORMAL): de oude tekens worden in één keer overschreven,
// zonder het veld eerst leeg te maken. Daardoor flikkert het scherm niet.
static void drawText(const char *text, int x, int y, GUI_COLOR color, const GUI_FONT *font)
{
    GUI_SetTextMode(GUI_TM_NORMAL);
    GUI_SetBkColor(GUI_BLACK);
    GUI_SetColor(color);
    GUI_SetFont(font);
    GUI_DispStringAt(text, x, y);
    GUI_DispCEOL();   // rest van de regel wissen als de nieuwe tekst korter is
}

static void drawCentered(const char *text, int y, GUI_COLOR color, const GUI_FONT *font)
{
    GUI_SetTextMode(GUI_TM_TRANS);
    GUI_SetColor(color);
    GUI_SetFont(font);
    GUI_DispStringHCenterAt(text, 120, y);
}

static void drawHeader(const char *title)
{
    GUI_SetBkColor(GUI_BLACK);
    GUI_Clear();
    GUI_SetColor(GUI_DARKCYAN);
    GUI_FillRect(0, 0, 239, 39);
    drawCentered(title, 8, GUI_WHITE, &GUI_Font24B_ASCII);
}

// ---------- scherm: app niet gestart ----------

static void drawOfflineScreen(void)
{
    drawHeader("FITNESS QUEST");
    GUI_SetColor(GUI_DARKRED);
    GUI_FillCircle(120, 110, 26);
    GUI_SetTextMode(GUI_TM_TRANS);            // "!" zonder zwart vlak op de rode cirkel
    drawCentered("!", 98, GUI_WHITE, &GUI_Font24B_ASCII);
    GUI_SetTextMode(GUI_TM_NORMAL);
    drawCentered("Niet gestart", 160, GUI_WHITE, &GUI_Font24B_ASCII);
    drawCentered("Start Fitness Quest", 200, GUI_GRAY, &GUI_Font16_ASCII);
    drawCentered("op je pc", 220, GUI_GRAY, &GUI_Font16_ASCII);
    offlineDots = 0;
    offlineMs = 0;
}

// Drie puntjes die om de 500 ms bijkomen: "wachten op de app"
static void updateOfflineDots(void)
{
    if (++offlineMs < 500) return;
    offlineMs = 0;
    offlineDots = (offlineDots + 1) % 4;
    char dots[8] = "";
    for (int i = 0; i < offlineDots; i++) strcat(dots, ". ");
    GUI_SetBkColor(GUI_BLACK);
    GUI_ClearRect(80, 240, 159, 262);
    drawCentered(dots, 242, GUI_DARKCYAN, &GUI_Font24B_ASCII);
}

// ---------- scherm: inloggen ----------

// 8 stippen in een cirkel (straal 30) rond (120, 190); één stip is fel en schuift rond.
static const int spinnerX[8] = {  0,  21, 30,  21,   0, -21, -30, -21 };
static const int spinnerY[8] = {-30, -21,  0,  21,  30,  21,   0, -21 };

static void drawSpinnerDot(int index, GUI_COLOR color)
{
    GUI_SetColor(color);
    GUI_FillCircle(120 + spinnerX[index], 190 + spinnerY[index], 6);
}

static void drawLoginScreen(void)
{
    drawHeader("FITNESS QUEST");
    drawCentered("Inloggen", 100, GUI_WHITE, &GUI_Font32B_ASCII);
    drawCentered("Log in in de app op je pc", 250, GUI_GRAY, &GUI_Font16_ASCII);
    for (int i = 0; i < 8; i++) drawSpinnerDot(i, GUI_DARKGRAY);
    spinnerStep = 0;
    spinnerMs = 0;
}

// Elke 100 ms: de vorige stip half oplichten, de nieuwe fel. Alleen twee stippen tekenen.
static void updateSpinner(void)
{
    if (++spinnerMs < 100) return;
    spinnerMs = 0;

    int previous = (spinnerStep + 7) % 8;
    drawSpinnerDot(previous, GUI_DARKGRAY);
    drawSpinnerDot(spinnerStep, GUI_GRAY);
    spinnerStep = (spinnerStep + 1) % 8;
    drawSpinnerDot(spinnerStep, GUI_DARKCYAN);
}

// ---------- scherm: welkom ----------

static void drawWelcomeScreen(void)
{
    char buf[24];

    drawHeader("FITNESS QUEST");
    drawCentered("Welkom,", 80, GUI_GRAY, &GUI_Font24B_ASCII);
    drawCentered(userName, 115, GUI_WHITE, &GUI_Font32B_ASCII);

    snprintf(buf, sizeof(buf), "Level %d", userLevel);
    GUI_SetColor(GUI_DARKCYAN);
    GUI_FillRoundedRect(70, 170, 169, 200, 8);
    drawCentered(buf, 176, GUI_WHITE, &GUI_Font16_ASCII);

    drawCentered("Start een workout", 225, GUI_GRAY, &GUI_Font16_ASCII);
    drawCentered("in de app", 245, GUI_GRAY, &GUI_Font16_ASCII);
}

// ---------- scherm: workout ----------

static void drawWorkoutScreen(void)
{
    drawHeader("WORKOUT");

    GUI_SetTextMode(GUI_TM_TRANS);
    GUI_SetColor(GUI_GRAY);
    GUI_SetFont(&GUI_Font16_ASCII);
    GUI_DispStringAt("DUUR", 12, 52);
    GUI_DispStringAt("VOLUME", 12, 118);
    GUI_DispStringAt("RUST", 12, 184);

    GUI_SetColor(GUI_DARKGRAY);
    GUI_DrawHLine(110, 12, 227);
    GUI_DrawHLine(176, 12, 227);
    GUI_DrawHLine(266, 12, 227);
    GUI_DrawRect(12, 244, 227, 256);

    // Alles opnieuw laten tekenen
    shownDuration[0] = '\0';
    shownVolume = -1;
    shownRest = -2;
    shownBarWidth = -1;
}

static void updateStats(void)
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

// Seconden rust over: 0 = klaar, -1 = geen rust
static int restLeft(void)
{
    if (mode == LED_REST) return (int)((restMs - t + 999) / 1000);
    if (restFinished) return 0;
    return -1;
}

static void updateRest(void)
{
    char buf[16];
    int left = restLeft();

    if (left != shownRest)
    {
        if (left < 0)       drawText("--:--", 12, 202, GUI_GRAY, &GUI_Font32B_ASCII);
        else if (left == 0) drawText("KLAAR!", 12, 202, GUI_GREEN, &GUI_Font32B_ASCII);
        else
        {
            snprintf(buf, sizeof(buf), "%02d:%02d", left / 60, left % 60);
            drawText(buf, 12, 202, GUI_YELLOW, &GUI_Font32B_ASCII);
        }
        shownRest = left;
    }

    // Balk binnenin 212 px: alleen het gele en het lege stuk tekenen, zodat hij vloeiend leegloopt.
    int w = 0;
    if (mode == LED_REST && restMs > 0 && t < restMs) w = (int)((212UL * (restMs - t)) / restMs);
    if (w != shownBarWidth)
    {
        if (w > 0)   { GUI_SetColor(GUI_YELLOW); GUI_FillRect(14, 246, 14 + w - 1, 254); }
        if (w < 212) { GUI_SetColor(GUI_BLACK);  GUI_FillRect(14 + w, 246, 225, 254); }
        shownBarWidth = w;
    }
}

// ---------- scherm: achievements ----------

static void drawAchievementsScreen(void)
{
    char buf[16];

    drawHeader("ACHIEVEMENTS");
    drawCentered("Bijna gehaald", 50, GUI_GRAY, &GUI_Font16_ASCII);

    if (itemCount == 0)
    {
        drawCentered("Alles gehaald!", 150, GUI_GREEN, &GUI_Font24B_ASCII);
        return;
    }

    for (int i = 0; i < itemCount; i++)
    {
        int y = 80 + i * 62;
        const ach_item_t *item = &items[i];

        GUI_SetTextMode(GUI_TM_TRANS);
        GUI_SetFont(&GUI_Font16_ASCII);
        GUI_SetColor(GUI_WHITE);
        GUI_DispStringAt(item->name, 12, y);

        snprintf(buf, sizeof(buf), "%d / %d", item->current, item->target);
        GUI_SetColor(GUI_GRAY);
        GUI_DispStringAt(buf, 170, y);

        // Voortgangsbalk 216 px breed
        int w = 0;
        if (item->target > 0) w = (216 * item->current) / item->target;
        if (w > 216) w = 216;
        GUI_SetColor(GUI_DARKGRAY);
        GUI_DrawRect(12, y + 22, 227, y + 36);
        if (w > 0)
        {
            GUI_SetColor(GUI_ORANGE);
            GUI_FillRect(13, y + 23, 13 + w - 1, y + 35);
        }
    }
}

// ---------- melding onderaan (op elk scherm) ----------

static void drawMessage(void)
{
    GUI_SetBkColor(GUI_BLACK);
    GUI_ClearRect(0, 272, 239, 319);
    if (message[0] != '\0')
    {
        drawCentered(message, 284, GUI_ORANGE, &GUI_Font24B_ASCII);
    }
}

static void showMessage(const char *text)
{
    strncpy(message, text, sizeof(message) - 1);
    message[sizeof(message) - 1] = '\0';
    messageMs = 3000;
    messageDirty = true;
}

static void switchScreen(screen_t next)
{
    screen = next;
    screenDirty = true;
}

// ---------- commando's ----------

// Een regel van de PC (zonder newline) verwerken
static void handle(const char *line)
{
    if (strcmp(line, "BYE") == 0)
    {
        // App sluit af: meteen "Niet gestart" tonen
        silentMs = OFFLINE_AFTER_MS;
        return;
    }

    silentMs = 0;
    if (!appOnline)
    {
        // Eerste bericht na offline: het gewenste scherm opnieuw tekenen
        appOnline = true;
        screenDirty = true;
    }
    if (strcmp(line, "PING") == 0) return;   // alleen hartslag

    if (strncmp(line, "STATS ", 6) == 0)
    {
        char d[16];
        long v;
        if (sscanf(line + 6, "%15s %ld", d, &v) == 2)
        {
            strcpy(duration, d);
            volumeKg = v;
        }
        return;
    }
    if (strcmp(line, "SCREEN LOGIN") == 0)        { switchScreen(SCREEN_LOGIN); return; }
    if (strcmp(line, "SCREEN WORKOUT") == 0)      { switchScreen(SCREEN_WORKOUT); return; }
    if (strcmp(line, "SCREEN ACHIEVEMENTS") == 0) { switchScreen(SCREEN_ACHIEVEMENTS); return; }
    if (strncmp(line, "WELCOME ", 8) == 0)
    {
        int level;
        char name[24];
        if (sscanf(line + 8, "%d %23[^\n]", &level, name) == 2)
        {
            userLevel = level;
            strcpy(userName, name);
            switchScreen(SCREEN_WELCOME);
        }
        return;
    }
    if (strcmp(line, "ACHCLEAR") == 0) { itemCount = 0; return; }
    if (strncmp(line, "ACHITEM ", 8) == 0)
    {
        ach_item_t item;
        if (itemCount < MAX_ITEMS &&
            sscanf(line + 8, "%d %d %23[^\n]", &item.current, &item.target, item.name) == 3)
        {
            items[itemCount++] = item;
        }
        return;
    }

    // LED-commando's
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

    char line[64];
    uint32_t len = 0;

    for (;;) {
        while (cyhal_uart_readable(&cy_retarget_io_uart_obj) > 0) {
            uint8_t c;
            if (cyhal_uart_getc(&cy_retarget_io_uart_obj, &c, 1) != CY_RSLT_SUCCESS) break;
            if (c == '\n') { line[len] = 0; handle(line); len = 0; }
            else if (c != '\r' && len < sizeof(line) - 1) line[len++] = (char)c;
        }

        cyhal_gpio_write(CYBSP_USER_LED, ledOn() ? CYBSP_LED_STATE_ON : CYBSP_LED_STATE_OFF);

        // Bij een ander scherm alles opnieuw opbouwen, daarna alleen wijzigingen tekenen
        // Lang niets gehoord: de app is niet gestart (of afgesloten)
        if (silentMs < OFFLINE_AFTER_MS) silentMs++;
        if (appOnline && silentMs >= OFFLINE_AFTER_MS)
        {
            appOnline = false;
            mode = LED_IDLE;
            screenDirty = true;
        }

        if (screenDirty && !appOnline)
        {
            drawOfflineScreen();
            screenDirty = false;
            messageDirty = true;
        }
        else if (screenDirty)
        {
            switch (screen) {
            case SCREEN_LOGIN:        drawLoginScreen(); break;
            case SCREEN_WELCOME:      drawWelcomeScreen(); break;
            case SCREEN_WORKOUT:      drawWorkoutScreen(); break;
            case SCREEN_ACHIEVEMENTS: drawAchievementsScreen(); break;
            }
            screenDirty = false;
            messageDirty = true;
        }

        if (!appOnline)                    updateOfflineDots();
        else if (screen == SCREEN_LOGIN)   updateSpinner();
        else if (screen == SCREEN_WORKOUT) { updateStats(); updateRest(); }

        if (messageDirty) { drawMessage(); messageDirty = false; }
        if (messageMs > 0 && --messageMs == 0) { message[0] = '\0'; messageDirty = true; }

        cyhal_system_delay_ms(1);
        t++;
    }
}
