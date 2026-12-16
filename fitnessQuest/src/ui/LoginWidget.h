#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

class QLineEdit;
class QDoubleSpinBox;
class QLabel;

namespace fq
{
class UserManager;

// Vereiste 51: useful Qt class (self made)
// LoginWidget is een eigen Qt-klasse (erft van QWidget, met Q_OBJECT, signalen en slots). Het is
// het inlog- en registreerscherm: gebruikersnaam, wachtwoord, gewicht en lengte.
class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    // Vereiste 43: 2 useful (modern) call-by-references
    // userManager is een referentie: het scherm gebruikt de UserManager van het hoofdvenster en
    // maakt geen kopie. Een referentie kan ook niet nullptr zijn, dus er is altijd een manager.
    explicit LoginWidget(UserManager& userManager, QWidget* parent = nullptr);

signals:
    // Vereiste 52: useful usage of signals/slots
    // Na een geslaagde registratie stuurt het scherm dit signaal. Het hoofdvenster luistert ernaar
    // en slaat de gebruikers op, zonder dat LoginWidget iets van bestanden hoeft te weten.
    void accountCreated();

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    UserManager& userManager;
    QLineEdit* usernameEdit;
    QLineEdit* passwordEdit;
    QDoubleSpinBox* weightEdit;
    QDoubleSpinBox* heightEdit;
    QLabel* statusLabel;
};
}

#endif // LOGINWIDGET_H
