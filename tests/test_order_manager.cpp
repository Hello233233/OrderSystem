#include <QtTest>
#include "dal/database_manager.h"
#include "dal/user_repo.h"
#include "dal/category_repo.h"
#include "dal/product_repo.h"
#include "dal/order_repo.h"
#include "domain/order_manager.h"
#include "domain/user.h"

class TestOrderManager : public QObject {
    Q_OBJECT

private:
    DatabaseManager* dm = nullptr;
    UserRepo* userRepo = nullptr;
    ProductRepo* productRepo = nullptr;
    OrderRepo* orderRepo = nullptr;
    OrderManager* manager = nullptr;
    int m_userId = 0;
    int m_productId1 = 0;
    int m_productId2 = 0;

private slots:
    void initTestCase();
    void testCreateOrderSuccess();
    void testCreateOrderInsufficientStock();
    void testCreateOrderProductNotFound();
    void testCancelOrder();
    void testConfirmAndShip();
};

void TestOrderManager::initTestCase()
{
    dm = new DatabaseManager(":memory:");
    QVERIFY(dm->open());

    userRepo    = new UserRepo(dm->database());
    productRepo = new ProductRepo(dm->database());
    orderRepo   = new OrderRepo(dm->database());
    manager     = new OrderManager(*orderRepo, *productRepo);

    CategoryRepo catRepo(dm->database());
    Category cat(0, "测试", "");
    catRepo.insert(cat);

    User u(0, "buyer", "pass", 0);
    userRepo->insert(u);
    m_userId = u.userId();

    Product p1(0, "商品A", 100.0, 10, "", cat.categoryId());
    Product p2(0, "商品B", 50.0, 3, "", cat.categoryId());
    productRepo->insert(p1);
    productRepo->insert(p2);
    m_productId1 = p1.productId();
    m_productId2 = p2.productId();
}

void TestOrderManager::testCreateOrderSuccess()
{
    auto order = manager->createOrder(m_userId, {{m_productId1, 2}, {m_productId2, 1}});
    QVERIFY(order.has_value());
    QCOMPARE(order->total(), 250.0);
    QCOMPARE(order->status(), OrderStatus::PENDING);
    QCOMPARE(order->items().size(), 2ul);

    auto p1 = productRepo->findById(m_productId1);
    QCOMPARE(p1->stock(), 8);
    auto p2 = productRepo->findById(m_productId2);
    QCOMPARE(p2->stock(), 2);
}

void TestOrderManager::testCreateOrderInsufficientStock()
{
    auto order = manager->createOrder(m_userId, {{m_productId2, 100}});
    QVERIFY(!order.has_value());
}

void TestOrderManager::testCreateOrderProductNotFound()
{
    auto order = manager->createOrder(m_userId, {{9999, 1}});
    QVERIFY(!order.has_value());
}

void TestOrderManager::testCancelOrder()
{
    auto order = manager->createOrder(m_userId, {{m_productId1, 1}});
    QVERIFY(order.has_value());
    int stockBefore = productRepo->findById(m_productId1)->stock();

    QVERIFY(manager->cancelOrder(order->orderId()));

    auto cancelled = orderRepo->findById(order->orderId());
    QCOMPARE(cancelled->status(), OrderStatus::CANCELLED);

    auto p1 = productRepo->findById(m_productId1);
    QCOMPARE(p1->stock(), stockBefore + 1);
}

void TestOrderManager::testConfirmAndShip()
{
    auto order = manager->createOrder(m_userId, {{m_productId1, 1}});
    QVERIFY(order.has_value());

    QVERIFY(manager->confirmOrder(order->orderId()));
    auto confirmed = orderRepo->findById(order->orderId());
    QCOMPARE(confirmed->status(), OrderStatus::CONFIRMED);

    QVERIFY(!manager->cancelOrder(order->orderId()));

    QVERIFY(manager->shipOrder(order->orderId()));
    auto shipped = orderRepo->findById(order->orderId());
    QCOMPARE(shipped->status(), OrderStatus::SHIPPED);

    QVERIFY(!manager->shipOrder(order->orderId()));
}

#include "test_order_manager.moc"
