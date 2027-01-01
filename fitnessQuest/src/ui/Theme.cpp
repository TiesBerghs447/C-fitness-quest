#include "Theme.h"

#include <QApplication>

namespace fq
{
namespace
{
// Alle kleuren van één thema. De stylesheet hieronder gebruikt ze, zo hebben alle thema's
// precies dezelfde vormen (ronde knoppen, kaarten) en verschillen ze alleen in kleur.
struct Palette
{
    QString window;      // achtergrond van het venster (mag een verloop zijn)
    QString sidebar;
    QString surface;     // knoppen, invoervelden, lijsten en tabellen
    QString hover;
    QString border;
    QString popup;       // uitklaplijsten en tooltips: altijd dekkend
    QString text;
    QString muted;
    QString accent;
    QString accentText;
    BodyMapColors map;
};

Palette paletteOf(Theme::Id id)
{
    switch (id)
    {
    case Theme::Id::DarkSport:
        return {"#0d0d0f", "#050506", "#1a1a1d", "#26262b", "#2e2e33", "#1a1a1d", "#f5f5f5", "#a1a1aa",
                "#fc4c02", "#ffffff", {QColor("#2a2420"), QColor("#09090a"), QColor("#3a2314")}};
    case Theme::Id::Light:
        return {"#f4f6f8", "#e9edf1", "#ffffff", "#eef2f5", "#d5dbe1", "#ffffff", "#1f2933", "#61707d",
                "#16a34a", "#ffffff", {QColor("#f2f4f7"), QColor("#c3ccd6"), QColor("#ffffff")}};
    case Theme::Id::Glass:
        // Glasmorfisme: een kleurrijk verloop met halfdoorzichtige "glazen" kaarten en een lichte
        // rand erop. Echte vervaging (blur) kan een Qt-stylesheet niet, de doorzichtigheid wel.
        return {"qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1f1c4d, stop:0.5 #5b2a86, stop:1 #0f6e8c)",
                "rgba(255, 255, 255, 18)", "rgba(255, 255, 255, 30)", "rgba(255, 255, 255, 55)",
                "rgba(255, 255, 255, 80)", "#2d2760", "#f4f4fb", "rgba(255, 255, 255, 180)",
                "#7ef0ff", "#10131f", {QColor("#3b2f73"), QColor("#0f1f3a"), QColor("#6a4fb0")}};
    case Theme::Id::DarkBlue:
    default:
        return {"#111827", "#0b1220", "#1f2937", "#2b3a4f", "#334155", "#1f2937", "#e5e7eb", "#94a3b8",
                "#38bdf8", "#0b1220", {QColor("#29303f"), QColor("#0a0d12"), QColor("#1a2438")}};
    }
}
}

QStringList Theme::names()
{
    return {"Donker blauw", "Donker sport", "Licht", "Glas"};
}

QString Theme::key(Id id)
{
    switch (id)
    {
    case Id::DarkSport:
        return "sport";
    case Id::Light:
        return "light";
    case Id::Glass:
        return "glass";
    case Id::DarkBlue:
    default:
        return "dark";
    }
}

Theme::Id Theme::fromKey(const QString& key)
{
    for (const Id id : {Id::DarkBlue, Id::DarkSport, Id::Light, Id::Glass})
    {
        if (Theme::key(id) == key)
        {
            return id;
        }
    }
    return Id::DarkBlue;
}

Theme::Id& Theme::currentId()
{
    static Id id = Id::DarkBlue;
    return id;
}

Theme::Id Theme::current()
{
    return currentId();
}

BodyMapColors Theme::bodyMapColors()
{
    return paletteOf(currentId()).map;
}

void Theme::apply(Id id)
{
    currentId() = id;
    qApp->setStyleSheet(styleSheet(id));
}

QString Theme::styleSheet(Id id)
{
    const Palette p = paletteOf(id);
    QString css = R"(
QMainWindow, QDialog { background: @window; }
QMenuBar, QStatusBar { background: transparent; color: @muted; }
QMenuBar::item { background: transparent; }
QWidget { color: @text; font-size: 10pt; }
QLabel { background: transparent; }
QStackedWidget, QScrollArea, QScrollArea > QWidget > QWidget { background: transparent; border: none; }
#sidebar { background: @sidebar; border-right: 1px solid @border; }
#sidebar QPushButton { text-align: left; padding: 9px 14px; border: none; background: transparent; }
#sidebar QPushButton:hover { background: @hover; }
#sidebar QPushButton:checked { background: @accent; color: @accentText; }
QPushButton { background: @surface; border: 1px solid @border; border-radius: 8px; padding: 6px 12px; }
QPushButton:hover { background: @hover; }
QPushButton:pressed, QPushButton:checked { background: @accent; color: @accentText; border-color: @accent; }
QPushButton:disabled { color: @muted; }
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QDateEdit {
    background: @surface; border: 1px solid @border; border-radius: 6px; padding: 4px 6px;
    selection-background-color: @accent; selection-color: @accentText; }
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus, QDateEdit:focus { border-color: @accent; }
QComboBox QAbstractItemView, QMenu, QCalendarWidget QWidget { background: @popup; selection-background-color: @accent; selection-color: @accentText; }
QListWidget, QTableWidget, QTextBrowser {
    background: @surface; border: 1px solid @border; border-radius: 10px; padding: 4px;
    selection-background-color: @accent; selection-color: @accentText; }
QTableWidget { gridline-color: @border; }
QHeaderView { background: transparent; border: none; }
QHeaderView::section { background: transparent; color: @muted; border: none; border-bottom: 1px solid @border; padding: 4px; }
QTableCornerButton::section { background: transparent; border: none; }
QProgressBar { background: @surface; border: 1px solid @border; border-radius: 6px; text-align: center; }
QProgressBar::chunk { background: @accent; border-radius: 5px; }
QCheckBox { background: transparent; }
QToolTip { background: @popup; color: @text; border: 1px solid @border; padding: 4px; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: @border; border-radius: 4px; min-height: 24px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: @border; border-radius: 4px; min-width: 24px; }
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
)";
    // Langste namen eerst vervangen, anders wordt "@accentText" half vervangen door "@accent".
    css.replace("@accentText", p.accentText);
    css.replace("@accent", p.accent);
    css.replace("@window", p.window);
    css.replace("@sidebar", p.sidebar);
    css.replace("@surface", p.surface);
    css.replace("@hover", p.hover);
    css.replace("@border", p.border);
    css.replace("@popup", p.popup);
    css.replace("@text", p.text);
    css.replace("@muted", p.muted);
    return css;
}
}
