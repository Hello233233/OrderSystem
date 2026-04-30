#include <QtTest>
#include "dal/database_manager.h"
#include "dal/user_repo.h"
#include "domain/user.h"

class TestUser : public QObject {
    Q_OBJECT

private:
    DatabaseManager* dm = nullptr;
    UserRepo* repo = nullptr;

private slots:
    void initTestCase();
    void testInsertAndFindByUsername();
    void testCheckPassword();
    void testIsAdmin();
    void testDuplicateUsername();
};

void TestUser::initTestCase()
{
    dm = new DatabaseManager(":memory:");
    QVERIFY(dm->open());
    repo = new UserRepo(dm->database());
}

void TestUser::testInsertAndFindByUsername()
{
    User u(0, "testuser", "123456", 0, "北京市", "13800138000");
    QVERIFY(repo->insert(u));
    QVERIFY(u.userId() > 0);

    auto found = repo->findByUsername("testuser");
    QVERIFY(found.has_value());
    QCOMPARE(found->address(), "北京市");
}

void TestUser::testCheckPassword()
{
    User u(0, "alice", "pass123", 0);
    QVERIFY(u.checkPassword("pass123"));
    QVERIFY(!u.checkPassword("wrong"));
}

void TestUser::testIsAdmin()
{
    User customer(0, "bob", "123", 0);
    User admin(0, "root", "admin", 1);
    QVERIFY(!customer.isAdmin());
    QVERIFY(admin.isAdmin());
}

void TestUser::testDuplicateUsername()
{
    User u1(0, "dupuser", "111", 0);
    QVERIFY(repo->insert(u1));

    User u2(0, "dupuser", "222", 0);
    QVERIFY(!repo->insert(u2));
}

#include "test_user.moc"
