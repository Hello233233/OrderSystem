#include "login_dialog.h"
#include "domain/user.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

LoginDialog::LoginDialog(UserRepo& userRepo, QWidget* parent)
    : QDialog(parent), m_userRepo(userRepo)
{
    setWindowTitle("订货系统 — 登录");
    setFixedSize(360, 240);

    auto* mainLayout = new QVBoxLayout(this);

    auto* titleLabel = new QLabel("订货管理系统");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    mainLayout->addSpacing(12);

    auto* formLayout = new QFormLayout();
    m_usernameEdit = new QLineEdit();
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    formLayout->addRow("用户名:", m_usernameEdit);
    formLayout->addRow("密  码:", m_passwordEdit);
    mainLayout->addLayout(formLayout);

    auto* btnLayout = new QHBoxLayout();
    auto* loginBtn = new QPushButton("登录");
    auto* registerBtn = new QPushButton("注册");
    loginBtn->setDefault(true);
    btnLayout->addStretch();
    btnLayout->addWidget(loginBtn);
    btnLayout->addWidget(registerBtn);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);

    m_statusLabel = new QLabel("");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("color: red;");
    mainLayout->addWidget(m_statusLabel);

    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLogin);
    connect(registerBtn, &QPushButton::clicked, this, &LoginDialog::onRegister);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLogin);
}

void LoginDialog::onLogin()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_statusLabel->setText("用户名和密码不能为空");
        return;
    }

    auto user = m_userRepo.findByUsername(username);
    if (!user.has_value()) {
        m_statusLabel->setText("用户不存在");
        return;
    }

    if (!user->checkPassword(password)) {
        m_statusLabel->setText("密码错误");
        return;
    }

    m_loggedInUserId = user->userId();
    m_loggedInRole = user->role();
    accept();
}

void LoginDialog::onRegister()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_statusLabel->setText("用户名和密码不能为空");
        return;
    }

    if (password.length() < 3) {
        m_statusLabel->setText("密码至少3位");
        return;
    }

    User newUser(0, username, password, 0);
    if (!m_userRepo.insert(newUser)) {
        m_statusLabel->setText("注册失败，用户名可能已被占用");
        return;
    }

    m_loggedInUserId = newUser.userId();
    m_loggedInRole = 0;
    QMessageBox::information(this, "注册成功", "注册成功！请登录");
    m_statusLabel->setText("注册成功，请点击登录");
}
