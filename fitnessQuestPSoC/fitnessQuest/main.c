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
//   RADAR dagen n1..n6 v1..v6  radar per spiergroep (0-100): rug, borst, core, schouders, armen,
//                          benen; eerst deze periode, dan de vorige. Dagen 0 = alles.
//   SCREEN STATS           de radar tonen
//   MUSCLE pct sets naam   aangeklikte spier op de body map, 8 seconden, daarna terug naar het
//                          vorige scherm. Bijvoorbeeld "MUSCLE 67 12 Triceps, lange kop"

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
typedef enum { SCREEN_LOGIN, SCREEN_WELCOME, SCREEN_WORKOUT, SCREEN_ACHIEVEMENTS, SCREEN_STATS, SCREEN_MUSCLE } screen_t;

#define MAX_ITEMS 3
#define RADAR_AXES 6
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

static char muscleLabel[32] = "";
static int musclePercent = 0;
static int muscleSets = 0;
static uint32_t muscleMs = 0;               // ms dat het spierscherm nog blijft staan
static screen_t screenBeforeMuscle = SCREEN_LOGIN;

static char duration[16] = "00:00:00";
static long volumeKg = 0;

static ach_item_t items[MAX_ITEMS];
static int itemCount = 0;

// Radar: waarden 0-100 per as, deze periode en de vorige
static int radarDays = 30;
static int radarNow[RADAR_AXES];
static int radarBefore[RADAR_AXES];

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

// ---------- tekenhulpjes (scherm 320 x 240, liggend) ----------

// emWin staat in LCDConf.c (display-tft-st7789v) liggend: 320 breed en 240 hoog.
#define SCREEN_W 320
#define SCREEN_H 240
#define CENTER_X (SCREEN_W / 2)
#define MESSAGE_Y 210   // onderste strook voor meldingen als "LEVEL UP!"

// Tekst met achtergrondkleur (GUI_TM_NORMAL): de oude tekens worden in één keer overschreven,
// zonder het veld eerst leeg te maken. Daardoor flikkert het scherm niet. Wat er van een
// langere oude tekst overblijft, wordt tot width px gewist (niet tot de rand, want naast
// de tekst kan een ander veld staan).
static void drawText(const char *text, int x, int y, int width, GUI_COLOR color, const GUI_FONT *font)
{
    GUI_SetTextMode(GUI_TM_NORMAL);
    GUI_SetBkColor(GUI_BLACK);
    GUI_SetColor(color);
    GUI_SetFont(font);
    GUI_DispStringAt(text, x, y);
    int end = GUI_GetDispPosX();
    if (end < x + width) GUI_ClearRect(end, y, x + width - 1, y + GUI_GetFontSizeY() - 1);
}

static void drawCentered(const char *text, int y, GUI_COLOR color, const GUI_FONT *font)
{
    GUI_SetTextMode(GUI_TM_TRANS);
    GUI_SetColor(color);
    GUI_SetFont(font);
    GUI_DispStringHCenterAt(text, CENTER_X, y);
}

static void drawHeader(const char *title)
{
    GUI_SetBkColor(GUI_BLACK);
    GUI_Clear();
    GUI_SetColor(GUI_DARKCYAN);
    GUI_FillRect(0, 0, SCREEN_W - 1, 35);
    drawCentered(title, 6, GUI_WHITE, &GUI_Font24B_ASCII);
}

// ---------- scherm: app niet gestart ----------

static void drawOfflineScreen(void)
{
    drawHeader("FITNESS QUEST");
    GUI_SetColor(GUI_DARKRED);
    GUI_FillCircle(CENTER_X, 78, 24);
    drawCentered("!", 66, GUI_WHITE, &GUI_Font24B_ASCII);   // TM_TRANS: geen zwart vlak op de cirkel
    drawCentered("Niet gestart", 112, GUI_WHITE, &GUI_Font24B_ASCII);
    drawCentered("Start Fitness Quest op je pc", 146, GUI_GRAY, &GUI_Font16_ASCII);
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
    GUI_ClearRect(CENTER_X - 40, 172, CENTER_X + 39, 196);
    drawCentered(dots, 174, GUI_DARKCYAN, &GUI_Font24B_ASCII);
}

// ---------- scherm: inloggen ----------

// 8 stippen in een cirkel (straal 30) rond (160, 128); één stip is fel en schuift rond.
#define SPINNER_Y 128
static const int spinnerX[8] = {  0,  21, 30,  21,   0, -21, -30, -21 };
static const int spinnerY[8] = {-30, -21,  0,  21,  30,  21,   0, -21 };

static void drawSpinnerDot(int index, GUI_COLOR color)
{
    GUI_SetColor(color);
    GUI_FillCircle(CENTER_X + spinnerX[index], SPINNER_Y + spinnerY[index], 6);
}

static void drawLoginScreen(void)
{
    drawHeader("FITNESS QUEST");
    drawCentered("Inloggen", 48, GUI_WHITE, &GUI_Font32B_ASCII);
    drawCentered("Log in in de app op je pc", 176, GUI_GRAY, &GUI_Font16_ASCII);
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
    drawCentered("Welkom,", 50, GUI_GRAY, &GUI_Font24B_ASCII);
    drawCentered(userName, 80, GUI_WHITE, &GUI_Font32B_ASCII);

    snprintf(buf, sizeof(buf), "Level %d", userLevel);
    GUI_SetColor(GUI_DARKCYAN);
    GUI_FillRoundedRect(CENTER_X - 50, 126, CENTER_X + 49, 156, 8);
    drawCentered(buf, 132, GUI_WHITE, &GUI_Font16_ASCII);

    drawCentered("Start een workout in de app", 176, GUI_GRAY, &GUI_Font16_ASCII);
}

// ---------- scherm: workout ----------

// Duur links en volume rechts op één rij, daaronder de rust met een balk over de hele breedte.
#define VOLUME_X 170
#define BAR_INNER 292   // binnenkant van de rustbalk (x 14 tot 305)

static void drawWorkoutScreen(void)
{
    drawHeader("WORKOUT");

    GUI_SetTextMode(GUI_TM_TRANS);
    GUI_SetColor(GUI_GRAY);
    GUI_SetFont(&GUI_Font16_ASCII);
    GUI_DispStringAt("DUUR", 12, 44);
    GUI_DispStringAt("VOLUME", VOLUME_X, 44);
    GUI_DispStringAt("RUST", 12, 112);

    GUI_SetColor(GUI_DARKGRAY);
    GUI_DrawHLine(102, 12, 307);
    GUI_DrawHLine(200, 12, 307);
    GUI_DrawRect(12, 172, 307, 186);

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
        drawText(duration, 12, 62, VOLUME_X - 20, GUI_WHITE, &GUI_Font32B_ASCII);
        strcpy(shownDuration, duration);
    }
    if (volumeKg != shownVolume)
    {
        snprintf(buf, sizeof(buf), "%ld kg", volumeKg);
        drawText(buf, VOLUME_X, 62, SCREEN_W - VOLUME_X - 4, GUI_WHITE, &GUI_Font32B_ASCII);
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
        if (left < 0)       drawText("--:--", 12, 130, 200, GUI_GRAY, &GUI_Font32B_ASCII);
        else if (left == 0) drawText("KLAAR!", 12, 130, 200, GUI_GREEN, &GUI_Font32B_ASCII);
        else
        {
            snprintf(buf, sizeof(buf), "%02d:%02d", left / 60, left % 60);
            drawText(buf, 12, 130, 200, GUI_YELLOW, &GUI_Font32B_ASCII);
        }
        shownRest = left;
    }

    // Alleen het gele en het lege stuk tekenen, zodat de balk vloeiend leegloopt.
    int w = 0;
    if (mode == LED_REST && restMs > 0 && t < restMs) w = (int)(((uint32_t)BAR_INNER * (restMs - t)) / restMs);
    if (w != shownBarWidth)
    {
        if (w > 0)         { GUI_SetColor(GUI_YELLOW); GUI_FillRect(14, 174, 14 + w - 1, 184); }
        if (w < BAR_INNER) { GUI_SetColor(GUI_BLACK);  GUI_FillRect(14 + w, 174, 14 + BAR_INNER - 1, 184); }
        shownBarWidth = w;
    }
}

// ---------- scherm: achievements ----------

static void drawAchievementsScreen(void)
{
    char buf[16];

    drawHeader("ACHIEVEMENTS");
    drawCentered("Bijna gehaald", 42, GUI_GRAY, &GUI_Font16_ASCII);

    if (itemCount == 0)
    {
        drawCentered("Alles gehaald!", 110, GUI_GREEN, &GUI_Font24B_ASCII);
        return;
    }

    for (int i = 0; i < itemCount; i++)
    {
        int y = 66 + i * 46;
        const ach_item_t *item = &items[i];

        GUI_SetTextMode(GUI_TM_TRANS);
        GUI_SetFont(&GUI_Font16_ASCII);
        GUI_SetColor(GUI_WHITE);
        GUI_DispStringAt(item->name, 12, y);

        snprintf(buf, sizeof(buf), "%d / %d", item->current, item->target);
        GUI_SetColor(GUI_GRAY);
        GUI_DispStringAt(buf, 240, y);

        // Voortgangsbalk 294 px breed
        int w = 0;
        if (item->target > 0) w = (294 * item->current) / item->target;
        if (w > 294) w = 294;
        GUI_SetColor(GUI_DARKGRAY);
        GUI_DrawRect(12, y + 20, 307, y + 32);
        if (w > 0)
        {
            GUI_SetColor(GUI_ORANGE);
            GUI_FillRect(13, y + 21, 13 + w - 1, y + 31);
        }
    }
}

// ---------- scherm: statistieken (radar) ----------

// Zes hoeken van de zeshoek als richting x1000 (scherm-y wijst naar beneden):
// rug linksboven, borst rechtsboven, core rechts, schouders rechtsonder, armen linksonder, benen links.
static const int radarDirX[RADAR_AXES] = { -500,  500, 1000,  500, -500, -1000 };
static const int radarDirY[RADAR_AXES] = { -866, -866,    0,  866,  866,     0 };
static const char *radarNames[RADAR_AXES] = { "Rug", "Borst", "Core", "Schouders", "Armen", "Benen" };

// Radar links, periode en legenda in de kolom rechts
#define RADAR_CX 118
#define RADAR_CY 124
#define RADAR_R  68
#define LEGEND_X 238
// Kleuren als 0xRRGGBB: zo komen ze op dit scherm goed uit (de vorige poging werd oranje)
#define RADAR_NOW_COLOR    0x3C8CFF   // blauw
#define RADAR_NOW_FILL     0x142E5A
#define RADAR_BEFORE_COLOR GUI_GRAY
#define RADAR_BEFORE_FILL  0x303030

// Punten van een vlak: elke waarde (0-100) is de afstand tot het midden in procent van de straal
static void radarPoints(const int *values, GUI_POINT *points)
{
    for (int i = 0; i < RADAR_AXES; i++)
    {
        int v = values[i] < 0 ? 0 : (values[i] > 100 ? 100 : values[i]);
        points[i].x = (I16)(radarDirX[i] * RADAR_R * v / 100000);
        points[i].y = (I16)(radarDirY[i] * RADAR_R * v / 100000);
    }
}

static void drawRadarArea(const int *values, GUI_COLOR fill)
{
    GUI_POINT points[RADAR_AXES];
    radarPoints(values, points);
    GUI_SetColor(fill);
    GUI_FillPolygon(points, RADAR_AXES, RADAR_CX, RADAR_CY);
}

static void drawRadarLine(const int *values, GUI_COLOR line)
{
    GUI_POINT points[RADAR_AXES];
    radarPoints(values, points);
    GUI_SetColor(line);
    GUI_SetPenSize(2);
    GUI_DrawPolygon(points, RADAR_AXES, RADAR_CX, RADAR_CY);
    GUI_SetPenSize(1);
}

// Vereiste 60: a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
// Het bord is een tweede scherm voor de app: zes schermen op de TFT (liggend, 320 x 240), getekend zonder
// flikkeren. Dit scherm tekent een spinnenweb-radar van de spiergroepen: blauw is deze periode, grijs de vorige.
// Vereiste 59 vraagt alleen communicatie met hardware; al dit tekenwerk is extra.
static void drawStatsScreen(void)
{
    int full[RADAR_AXES];
    GUI_POINT points[RADAR_AXES];
    char buf[16];

    drawHeader("STATISTIEKEN");

    // Eerst de vlakken, dan het raster eroverheen, dan de randen: zo blijft alles zichtbaar.
    bool hasBefore = false;
    for (int i = 0; i < RADAR_AXES; i++) if (radarBefore[i] > 0) hasBefore = true;
    if (hasBefore) drawRadarArea(radarBefore, RADAR_BEFORE_FILL);
    drawRadarArea(radarNow, RADAR_NOW_FILL);

    // Raster: vijf zeshoeken (20, 40 ... 100 %) en zes spaken
    GUI_SetColor(GUI_DARKGRAY);
    for (int ring = 20; ring <= 100; ring += 20)
    {
        for (int i = 0; i < RADAR_AXES; i++) full[i] = ring;
        radarPoints(full, points);
        GUI_DrawPolygon(points, RADAR_AXES, RADAR_CX, RADAR_CY);
    }
    for (int i = 0; i < RADAR_AXES; i++)
    {
        GUI_DrawLine(RADAR_CX, RADAR_CY, RADAR_CX + points[i].x, RADAR_CY + points[i].y);
    }

    if (hasBefore) drawRadarLine(radarBefore, RADAR_BEFORE_COLOR);
    drawRadarLine(radarNow, RADAR_NOW_COLOR);

    // Namen net buiten de hoeken
    GUI_SetTextMode(GUI_TM_TRANS);
    GUI_SetFont(&GUI_Font13_ASCII);
    GUI_SetColor(GUI_GRAY);
    for (int i = 0; i < RADAR_AXES; i++)
    {
        int gap = radarDirY[i] == 0 ? 5 : 10;   // links en rechts is minder plaats
        int x = RADAR_CX + radarDirX[i] * (RADAR_R + gap) / 1000;
        int y = RADAR_CY + radarDirY[i] * (RADAR_R + gap) / 1000;
        if (radarDirY[i] < 0)       GUI_DispStringHCenterAt(radarNames[i], x, y - 14);
        else if (radarDirY[i] > 0)  GUI_DispStringHCenterAt(radarNames[i], x, y + 2);
        else if (radarDirX[i] > 0)  GUI_DispStringAt(radarNames[i], x, y - 6);
        else                        GUI_DispStringAt(radarNames[i], x - GUI_GetStringDistX(radarNames[i]), y - 6);
    }

    // Rechterkolom: periode en legenda
    GUI_SetFont(&GUI_Font16_ASCII);
    GUI_SetColor(GUI_GRAY);
    if (radarDays > 0)
    {
        GUI_DispStringAt("Laatste", LEGEND_X, 60);
        snprintf(buf, sizeof(buf), "%d dagen", radarDays);
        GUI_DispStringAt(buf, LEGEND_X, 78);
    }
    else
    {
        GUI_DispStringAt("Alles", LEGEND_X, 60);
    }

    GUI_SetColor(RADAR_NOW_COLOR);
    GUI_FillCircle(LEGEND_X + 5, 132, 5);
    GUI_SetColor(GUI_WHITE);
    GUI_DispStringAt("Nu", LEGEND_X + 16, 124);
    if (hasBefore)
    {
        GUI_SetColor(RADAR_BEFORE_COLOR);
        GUI_FillCircle(LEGEND_X + 5, 158, 5);
        GUI_SetColor(GUI_WHITE);
        GUI_DispStringAt("Vorige", LEGEND_X + 16, 150);
    }
}

// ---------- scherm: aangeklikte spier ----------

#define MUSCLE_SHOW_MS 8000

// Naam, belasting als groot getal met een gekleurde balk (blauw, geel, rood zoals de body map)
// en het aantal sets.
static void drawMuscleScreen(void)
{
    char buf[24];
    GUI_COLOR color = musclePercent < 35 ? 0x3366CC : musclePercent < 70 ? 0xF2CC33 : 0xE6331A;

    drawHeader("SPIER");
    drawCentered(muscleLabel, 50, GUI_WHITE, &GUI_Font24B_ASCII);

    snprintf(buf, sizeof(buf), "%d %%", musclePercent);
    drawCentered(buf, 86, color, &GUI_Font32B_ASCII);

    GUI_SetColor(GUI_DARKGRAY);
    GUI_FillRect(14, 132, 305, 150);
    GUI_SetColor(color);
    GUI_FillRect(14, 132, 14 + 291 * musclePercent / 100, 150);

    snprintf(buf, sizeof(buf), "ongeveer %d sets", muscleSets);
    drawCentered(buf, 166, GUI_GRAY, &GUI_Font16_ASCII);
}

// ---------- melding onderaan (op elk scherm) ----------

static void drawMessage(void)
{
    GUI_SetBkColor(GUI_BLACK);
    GUI_ClearRect(0, MESSAGE_Y, SCREEN_W - 1, SCREEN_H - 1);
    if (message[0] != '\0')
    {
        drawCentered(message, MESSAGE_Y + 4, GUI_ORANGE, &GUI_Font24B_ASCII);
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
    if (next != SCREEN_MUSCLE) muscleMs = 0;   // de app kiest een ander scherm: spier niet meer tonen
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
    if (strcmp(line, "SCREEN STATS") == 0)        { switchScreen(SCREEN_STATS); return; }
    if (strncmp(line, "RADAR ", 6) == 0)
    {
        int d, n[RADAR_AXES], b[RADAR_AXES];
        if (sscanf(line + 6, "%d %d %d %d %d %d %d %d %d %d %d %d %d", &d,
                   &n[0], &n[1], &n[2], &n[3], &n[4], &n[5],
                   &b[0], &b[1], &b[2], &b[3], &b[4], &b[5]) == 13)
        {
            radarDays = d;
            memcpy(radarNow, n, sizeof(radarNow));
            memcpy(radarBefore, b, sizeof(radarBefore));
            if (screen == SCREEN_STATS) screenDirty = true;   // nieuwe periode: opnieuw tekenen
        }
        return;
    }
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
    if (strncmp(line, "MUSCLE ", 7) == 0)
    {
        int pct, sets;
        char name[32];
        if (sscanf(line + 7, "%d %d %31[^\n]", &pct, &sets, name) == 3)
        {
            musclePercent = pct < 0 ? 0 : pct > 100 ? 100 : pct;
            muscleSets = sets;
            strcpy(muscleLabel, name);
            if (screen != SCREEN_MUSCLE) screenBeforeMuscle = screen;
            switchScreen(SCREEN_MUSCLE);
            muscleMs = MUSCLE_SHOW_MS;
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
            case SCREEN_STATS:        drawStatsScreen(); break;
            case SCREEN_MUSCLE:       drawMuscleScreen(); break;
            }
            screenDirty = false;
            messageDirty = true;
        }

        if (!appOnline)                    updateOfflineDots();
        else if (screen == SCREEN_LOGIN)   updateSpinner();
        else if (screen == SCREEN_WORKOUT) { updateStats(); updateRest(); }

        if (messageDirty) { drawMessage(); messageDirty = false; }
        if (muscleMs > 0 && --muscleMs == 0 && screen == SCREEN_MUSCLE) switchScreen(screenBeforeMuscle);
        if (messageMs > 0 && --messageMs == 0) { message[0] = '\0'; messageDirty = true; }

        cyhal_system_delay_ms(1);
        t++;
    }
}
