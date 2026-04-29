#pragma once
#include <QSqlDatabase>
#include <optional>
#include <vector>
#include "domain/user.h"

class UserRepo {
public:
    explicit UserRepo(QSqlDatabase& db);

    std::optional<User> findByUsername(const QString& username);
    std::optional<User> findById(int id);
    bool insert(User& user);
    bool update(const User& user);

private:
    QSqlDatabase& m_db;
};
