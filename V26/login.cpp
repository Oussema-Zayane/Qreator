#include "login.h"
#include "connection.h"

#include <QLabel>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QIcon>

Login::Login(QWidget *parent)
    : QDialog(parent), authenticated(false)
{
    setWindowTitle("Connexion Administrateur");
    setFixedSize(700, 350);

    setStyleSheet(
        "QDialog { background-color: #f8f9fa; }"
        "QLabel { color: #2c3e50; font-weight: bold; font-size: 12pt; }"
        "QLineEdit { "
        "   border: 2px solid #A7C7E7; "
        "   border-radius: 6px; "
        "   padding: 6px; "
        "   background-color: white; "
        "   font-size: 11pt; "
        "} "
        "QPushButton { "
        "   background-color: #A7C7E7; "
        "   color: white; "
        "   border: none; "
        "   padding: 10px 20px; "
        "   border-radius: 6px; "
        "   font-weight: bold; "
        "   font-size: 11pt; "
        "} "
        "QPushButton:hover { background-color: #95B8E7; }"
        );

    QLabel *title = new QLabel("Connexion Administrateur");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 18pt; font-weight: 700; color: #4D4F52;");

    QLabel *emailLabel = new QLabel("Email :");
    QLabel *passwordLabel = new QLabel("Mot de passe :");

    emailField = new QLineEdit();
    passwordField = new QLineEdit();
    passwordField->setEchoMode(QLineEdit::Password);

    loginButton = new QPushButton("Se connecter");

    QVBoxLayout *formLayout = new QVBoxLayout();
    formLayout->setSpacing(12);
    formLayout->addWidget(title);

    formLayout->addWidget(emailLabel);
    formLayout->addWidget(emailField);

    formLayout->addWidget(passwordLabel);
    formLayout->addWidget(passwordField);

    formLayout->addWidget(loginButton);

    QWidget *center = new QWidget(this);
    center->setLayout(formLayout);
    center->setFixedWidth(400);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->addStretch();
    mainLayout->addWidget(center);
    mainLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, &Login::attemptLogin);
}

bool Login::isAuthenticated() const {
    return authenticated;
}

void Login::attemptLogin()
{
    QString email = emailField->text().trimmed();
    QString password = passwordField->text().trimmed();

    if (email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs.");
        return;
    }

    // 🌟 mot de passe fixe
    if (password != "admin") {
        QMessageBox::warning(this, "Erreur", "Mot de passe incorrect.");
        return;
    }

    // 🌟 Vérification email dans la table employe
    QSqlQuery q;
    q.prepare("SELECT role, nom FROM employe WHERE email = :email");
    q.bindValue(":email", email);

    if (!q.exec()) {
        QMessageBox::warning(this, "Erreur SQL", q.lastError().text());
        return;
    }

    if (!q.next()) {
        QMessageBox::warning(this, "Erreur", "Email introuvable.");
        return;
    }

    authenticated = true;
    accept();
}
