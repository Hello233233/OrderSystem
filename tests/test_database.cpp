// tests/test_database.cpp
#include <QtTest>
#include <QSqlQuery>
#include "dal/database_manager.h"

class TestDatabase : public QObject {
    Q_OBJECT

private slots:
    void testOpenAndCreateTables();
    void testTablesExist();
};

void TestDatabase::testOpenAndCreateTables()
{
    DatabaseManager dm(":memory:");
    QVERIFY(dm.open());
    QVERIFY(dm.isOpen());
}

void TestDatabase::testTablesExist()
{
    DatabaseManager dm(":memory:");
    QVERIFY(dm.open());

    QStringList expected = {"users", "categories", "products", "orders", "order_items"};
    for (const auto& table : expected) {
        QSqlQuery q(dm.database());
        q.prepare("SELECT name FROM sqlite_master WHERE type='table' AND name=:name");
        q.bindValue(":name", table);
        QVERIFY(q.exec());
        QVERIFY(q.next());
    }
}

#include "test_database.moc"
