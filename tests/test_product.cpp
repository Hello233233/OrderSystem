#include <QtTest>
#include "dal/database_manager.h"
#include "dal/category_repo.h"
#include "dal/product_repo.h"
#include "domain/product.h"

class TestProduct : public QObject {
    Q_OBJECT

private:
    DatabaseManager* dm = nullptr;
    ProductRepo* repo = nullptr;
    int m_catId = 0;

private slots:
    void initTestCase();
    void testInsertAndFindById();
    void testSearch();
    void testGetAll();
    void testUpdate();
    void testUpdateStock();
    void testRemove();
};

void TestProduct::initTestCase()
{
    dm = new DatabaseManager(":memory:");
    QVERIFY(dm->open());

    CategoryRepo catRepo(dm->database());
    Category cat(0, "测试分类", "");
    catRepo.insert(cat);
    m_catId = cat.categoryId();

    repo = new ProductRepo(dm->database());
}

void TestProduct::testInsertAndFindById()
{
    Product p(0, "机械键盘", 299.0, 50, "青轴", m_catId);
    QVERIFY(repo->insert(p));
    QVERIFY(p.productId() > 0);

    auto found = repo->findById(p.productId());
    QVERIFY(found.has_value());
    QCOMPARE(found->name(), "机械键盘");
    QCOMPARE(found->price(), 299.0);
    QCOMPARE(found->stock(), 50);
}

void TestProduct::testSearch()
{
    Product mouse(0, "无线鼠标", 99.0, 200, "", m_catId);
    repo->insert(mouse);
    Product pad(0, "鼠标垫", 29.0, 500, "", m_catId);
    repo->insert(pad);

    auto results = repo->search("鼠标");
    QCOMPARE(results.size(), 2);
}

void TestProduct::testGetAll()
{
    auto all = repo->getAll();
    QVERIFY(all.size() >= 3);
}

void TestProduct::testUpdate()
{
    Product p(0, "旧商品", 10.0, 10, "", m_catId);
    repo->insert(p);
    p.setName("新商品");
    p.setPrice(20.0);
    QVERIFY(repo->update(p));

    auto found = repo->findById(p.productId());
    QCOMPARE(found->name(), "新商品");
    QCOMPARE(found->price(), 20.0);
}

void TestProduct::testUpdateStock()
{
    Product p(0, "库存测试", 50.0, 100, "", m_catId);
    repo->insert(p);
    QVERIFY(repo->updateStock(p.productId(), 80));

    auto found = repo->findById(p.productId());
    QCOMPARE(found->stock(), 80);
}

void TestProduct::testRemove()
{
    Product p(0, "待删除商品", 1.0, 1, "", m_catId);
    repo->insert(p);
    QVERIFY(repo->remove(p.productId()));
    QVERIFY(!repo->findById(p.productId()).has_value());
}

#include "test_product.moc"
