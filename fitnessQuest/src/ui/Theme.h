#ifndef THEME_H
#define THEME_H

#include <QColor>
#include <QString>
#include <QStringList>

namespace fq
{
// Kleuren van de 3D-body map, zodat de achtergrond bij het thema past
struct BodyMapColors
{
    QColor top;
    QColor bottom;
    QColor glow;
};

// De vier thema's van de app. Elk thema is één Qt-stylesheet die voor het hele programma geldt
// (qApp->setStyleSheet), plus de kleuren van de body map. De keuze wordt per gebruiker bewaard.
class Theme
{
public:
    enum class Id
    {
        DarkBlue,
        DarkSport,
        Light,
        Glass
    };

    static QStringList names();                 // voor de keuzelijst, in de volgorde van Id
    static QString key(Id id);                  // naam in users.json, bv. "glass"
    static Id fromKey(const QString& key);      // onbekend of leeg = DarkBlue

    static void apply(Id id);                   // stylesheet op de hele app zetten
    static Id current();
    static BodyMapColors bodyMapColors();       // van het huidige thema

    static QString styleSheet(Id id);

private:
    static Id& currentId();   // static in een functie: één plek voor het gekozen thema, geen globale variabele
};
}

#endif // THEME_H
