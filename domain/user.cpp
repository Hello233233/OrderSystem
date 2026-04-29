#include "user.h"

User::User(int id, const QString& username, const QString& password, int role,
           const QString& address, const QString& phone)
    : m_userId(id), m_username(username), m_password(password), m_role(role),
      m_address(address), m_phone(phone)
{
}

bool User::checkPassword(const QString& input) const
{
    return m_password == input;
}
