#pragma once
#include <QString>

class User {
public:
    User() = default;
    User(int id, const QString& username, const QString& password, int role,
         const QString& address = "", const QString& phone = "");

    int userId() const { return m_userId; }
    QString username() const { return m_username; }
    QString password() const { return m_password; }
    int role() const { return m_role; }
    QString address() const { return m_address; }
    QString phone() const { return m_phone; }

    void setUserId(int id) { m_userId = id; }
    void setUsername(const QString& v) { m_username = v; }
    void setPassword(const QString& v) { m_password = v; }
    void setRole(int r) { m_role = r; }
    void setAddress(const QString& v) { m_address = v; }
    void setPhone(const QString& v) { m_phone = v; }

    bool checkPassword(const QString& input) const;
    bool isAdmin() const { return m_role == 1; }

private:
    int m_userId = 0;
    QString m_username;
    QString m_password;
    int m_role = 0;
    QString m_address;
    QString m_phone;
};
