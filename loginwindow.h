#pragma once

#include "ElaWindow.h"
#include "user.h"

class CardWidget;
class ElaLineEdit;
class ElaText;
class StudentRoster;

class LoginWindow final : public ElaWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(const StudentRoster &roster, QWidget *parent = nullptr);

signals:
    void loginSuccess(const User &user);

private:
    void setupUI();
    void onLoginButtonClicked();
    void onAccountInfoButtonClicked();
    void showLoginError(const QString &message);

    const StudentRoster &m_roster;
    CardWidget *m_loginCard;
    ElaText *m_feedback;
    ElaLineEdit *m_usernameInput;
    ElaLineEdit *m_passwordInput;
};
