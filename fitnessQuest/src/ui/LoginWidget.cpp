#include "LoginWidget.h"
#include "UserManager.h"

#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace fq
{
// Vereiste 56: meaningful usage of a GUI (not just a screen that shows some text and a textfield)
// Een echt inlogscherm met invoervelden, knoppen en foutmeldingen, gekoppeld aan UserManager.
// Vereiste 42: dynamic memory removing (delete or kill children)
// Alle widgets hier krijgen this als parent. Qt ruimt kinderen automatisch op als hun parent
// verdwijnt, dus er is geen delete nodig en er lekt niets.
LoginWidget::LoginWidget(UserManager& userManager, QWidget* parent)
    : QWidget(parent), userManager(userManager)
{
    usernameEdit = new QLineEdit(this);
    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);   // tekens als bolletjes tonen

    weightEdit = new QDoubleSpinBox(this);
    weightEdit->setRange(20.0, 300.0);
    weightEdit->setValue(75.0);
    weightEdit->setSuffix(" kg");

    heightEdit = new QDoubleSpinBox(this);
    heightEdit->setRange(100.0, 250.0);
    heightEdit->setValue(175.0);
    heightEdit->setSuffix(" cm");

    statusLabel = new QLabel(this);

    QPushButton* loginButton = new QPushButton("Inloggen", this);
    QPushButton* registerButton = new QPushButton("Account maken", this);

    QFormLayout* form = new QFormLayout;
    form->addRow("Gebruikersnaam", usernameEdit);
    form->addRow("Wachtwoord", passwordEdit);
    form->addRow("Gewicht (bij account maken)", weightEdit);
    form->addRow("Lengte (bij account maken)", heightEdit);

    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(loginButton);
    buttons->addWidget(registerButton);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addLayout(buttons);
    layout->addWidget(statusLabel);

    // Vereiste 52: useful usage of signals/slots
    // Een klik op een knop (signaal clicked) roept onze eigen functie (slot) aan.
    connect(loginButton, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(registerButton, &QPushButton::clicked, this, &LoginWidget::onRegisterClicked);
}

void LoginWidget::onLoginClicked()
{
    // Bij succes stuurt UserManager zelf het signaal userLoggedIn, daar reageert het hoofdvenster op.
    bool ok = userManager.login(usernameEdit->text().toStdString(),
                                passwordEdit->text().toStdString());
    if (!ok)
    {
        statusLabel->setText("Gebruikersnaam of wachtwoord klopt niet.");
        return;
    }
    statusLabel->clear();
    passwordEdit->clear();
}

void LoginWidget::onRegisterClicked()
{
    bool ok = userManager.registerUser(usernameEdit->text().toStdString(),
                                       passwordEdit->text().toStdString(),
                                       weightEdit->value(), heightEdit->value());
    if (!ok)
    {
        statusLabel->setText("Account maken lukt niet: naam of wachtwoord is leeg, of de naam bestaat al.");
        return;
    }
    statusLabel->setText("Account gemaakt. Je kunt nu inloggen.");
    emit accountCreated();
}
}
