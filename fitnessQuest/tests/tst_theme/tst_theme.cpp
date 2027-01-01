#include <QtTest>
#include <QApplication>
#include "Theme.h"

class TstTheme : public QObject
{
    Q_OBJECT

private slots:
    void keyRoundTrip();
    void unknownKeyGivesDefault();
    void styleSheetHasNoPlaceholdersLeft();
    void applyChangesCurrentTheme();
};

// Elke naam in users.json geeft weer hetzelfde thema terug
void TstTheme::keyRoundTrip()
{
    for (const fq::Theme::Id id : {fq::Theme::Id::DarkBlue, fq::Theme::Id::DarkSport, fq::Theme::Id::Light, fq::Theme::Id::Glass})
    {
        QVERIFY(fq::Theme::fromKey(fq::Theme::key(id)) == id);
    }
    QCOMPARE(fq::Theme::names().size(), 4);
}

// Oude bestanden hebben geen thema: dan het standaardthema, geen crash
void TstTheme::unknownKeyGivesDefault()
{
    QVERIFY(fq::Theme::fromKey("") == fq::Theme::Id::DarkBlue);
    QVERIFY(fq::Theme::fromKey("bestaat-niet") == fq::Theme::Id::DarkBlue);
}

// Alle @kleur-plekken in de stylesheet moeten vervangen zijn, anders negeert Qt die regels
void TstTheme::styleSheetHasNoPlaceholdersLeft()
{
    for (const fq::Theme::Id id : {fq::Theme::Id::DarkBlue, fq::Theme::Id::DarkSport, fq::Theme::Id::Light, fq::Theme::Id::Glass})
    {
        QVERIFY(!fq::Theme::styleSheet(id).contains('@'));
    }
}

void TstTheme::applyChangesCurrentTheme()
{
    fq::Theme::apply(fq::Theme::Id::Glass);
    QVERIFY(fq::Theme::current() == fq::Theme::Id::Glass);
    QVERIFY(qApp->styleSheet().contains("qlineargradient"));
    fq::Theme::apply(fq::Theme::Id::Light);
    QVERIFY(fq::Theme::bodyMapColors().bottom.lightnessF() > 0.5);
}

QTEST_MAIN(TstTheme)
#include "tst_theme.moc"
