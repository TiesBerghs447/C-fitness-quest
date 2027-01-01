#ifndef BODYMAPPANEL_H
#define BODYMAPPANEL_H

#include <QWidget>

#include "Muscle.h"

class QLabel;
class QPushButton;
class QTextBrowser;
class QUrl;
class QVBoxLayout;

namespace fq
{
class BodyMapWidget;

// Vereiste 51: useful Qt class (self made)
// Het 3D-lichaam met alles eromheen, zodat de workout-, geschiedenis- en statistiekenpagina
// hetzelfde tonen: een titel, het lichaam, knoppen (voor, achter, heel lichaam, herstel, opslaan),
// een balans-waarschuwing en uitleg over de aangeklikte spier met de oefeningen die hem het best
// trainen. Erft van QWidget.
class BodyMapPanel : public QWidget
{
    Q_OBJECT

public:
    explicit BodyMapPanel(QWidget* parent = nullptr);

    BodyMapWidget* map() const { return bodyMap; }
    void setTitle(const QString& title);
    QVBoxLayout* buttonArea() const { return buttons; }   // pagina's kunnen hier eigen knoppen kwijt

    // Balans-waarschuwingen tonen (niet zinvol bij één workout: een borstdag is altijd scheef)
    void setShowBalance(bool show);

signals:
    void addExerciseRequested(const QString& name);   // + bij een oefening in de uitleg
    void muscleShown(const QString& name, int percent, double sets);   // voor het TFT-scherm

private slots:
    void showAdvice(Muscle muscle, double load);
    void clearAdvice();
    void updateBalance();
    void onLinkClicked(const QUrl& url);
    void saveImage();

private:
    QLabel* titleLabel;
    BodyMapWidget* bodyMap;
    QLabel* balanceLabel;
    QTextBrowser* advice;
    QVBoxLayout* buttons;
    QPushButton* recoveryButton;
    bool showBalance = true;
};
}

#endif // BODYMAPPANEL_H
