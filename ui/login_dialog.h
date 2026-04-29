#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "dal/user_repo.h"

class User;

class LoginDialog : public QDialog {
    Q_OBJECT

public:
    explicit LoginDialog(UserRepo& userRepo, QWidget* parent = nullptr);

    int loggedInUserId() const { return m_loggedInUserId; }
    int loggedInRole() const { return m_loggedInRole; }

private slots:
    void onLogin();
    void onRegister();

private:
    UserRepo& m_userRepo;
    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QLabel* m_statusLabel;
    int m_loggedInUserId = 0;
    int m_loggedInRole = 0;
};
