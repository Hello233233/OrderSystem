// dal/database_manager.h
#pragma once
#include <QSqlDatabase>
#include <QString>

class DatabaseManager {
public:
    explicit DatabaseManager(const QString& dbPath = "order_system.db");
    ~DatabaseManager();

    bool open();
    void close();
    bool isOpen() const;
    QSqlDatabase& database();

private:
    bool createTables();
    QString m_dbPath;
    QSqlDatabase m_db;
};
