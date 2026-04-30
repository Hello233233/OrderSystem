#include <QtTest>
#include "dal/database_manager.h"
#include "dal/category_repo.h"
#include "domain/category.h"

class TestCategory : public QObject {
    Q_OBJECT

private:
    DatabaseManager* dm = nullptr;
    CategoryRepo* repo = nullptr;

private slots:
    void initTestCase();
    void testInsert();
    void testFindById();
    void testGetAll();
    void testUpdate();
    void testRemove();
};

void TestCategory::initTestCase()
{
    dm = new DatabaseManager(":memory:");
    QVERIFY(dm->open());
    repo = new CategoryRepo(dm->database());
}

void TestCategory::testInsert()
{
    Category cat(0, "电子产品", "手机电脑等");
    QVERIFY(repo->insert(cat));
    QVERIFY(cat.categoryId() > 0);
}

void TestCategory::testFindById()
{
    Category cat(0, "图书", "书籍杂志");
    QVERIFY(repo->insert(cat));
    int id = cat.categoryId();

    auto found = repo->findById(id);
    QVERIFY(found.has_value());
    QCOMPARE(found->name(), "图书");
}

void TestCategory::testGetAll()
{
    auto all = repo->getAll();
    QVERIFY(all.size() >= 2);
}

void TestCategory::testUpdate()
{
    Category cat(0, "旧名称", "");
    QVERIFY(repo->insert(cat));
    cat.setName("新名称");
    QVERIFY(repo->update(cat));

    auto found = repo->findById(cat.categoryId());
    QCOMPARE(found->name(), "新名称");
}

void TestCategory::testRemove()
{
    Category cat(0, "待删除", "");
    QVERIFY(repo->insert(cat));
    int id = cat.categoryId();
    QVERIFY(repo->remove(id));

    auto found = repo->findById(id);
    QVERIFY(!found.has_value());
}

#include "test_category.moc"
