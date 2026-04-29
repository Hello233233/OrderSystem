#include "user_repo.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

UserRepo::UserRepo(QSqlDatabase& db) : m_db(db) {}

std::optional<User> UserRepo::findByUsername(const QString& username)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, username, password, role, address, phone FROM users WHERE username = :u");
    q.bindValue(":u", username);
    if (q.exec() && q.next()) {
        return User(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                    q.value(3).toInt(), q.value(4).toString(), q.value(5).toString());
    }
    return std::nullopt;
}

std::optional<User> UserRepo::findById(int id)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, username, password, role, address, phone FROM users WHERE id = :id");
    q.bindValue(":id", id);
    if (q.exec() && q.next()) {
        return User(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                    q.value(3).toInt(), q.value(4).toString(), q.value(5).toString());
    }
    return std::nullopt;
}

bool UserRepo::insert(User& user)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO users (username, password, role, address, phone) "
              "VALUES (:u, :p, :r, :a, :ph)");
    q.bindValue(":u", user.username());
    q.bindValue(":p", user.password());
    q.bindValue(":r", user.role());
    q.bindValue(":a", user.address());
    q.bindValue(":ph", user.phone());
    if (!q.exec()) {
        qWarning() << "UserRepo::insert failed:" << q.lastError().text();
        return false;
    }
    user.setUserId(q.lastInsertId().toInt());
    return true;
}

bool UserRepo::update(const User& user)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE users SET username = :u, password = :p, role = :r, "
              "address = :a, phone = :ph WHERE id = :id");
    q.bindValue(":u", user.username());
    q.bindValue(":p", user.password());
    q.bindValue(":r", user.role());
    q.bindValue(":a", user.address());
    q.bindValue(":ph", user.phone());
    q.bindValue(":id", user.userId());
    return q.exec();
}
