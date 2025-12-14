#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    bool isAuthenticated() const;

private slots:
    void attemptLogin();

private:
    QLineEdit *emailField;
    QLineEdit *passwordField;
    QPushButton *loginButton;

    bool authenticated;
};

#endif // LOGIN_H
