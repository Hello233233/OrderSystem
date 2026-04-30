#include <QtTest>
#include "domain/order.h"
#include "domain/order_item.h"
#include "domain/order_status.h"

class TestOrder : public QObject {
    Q_OBJECT

private slots:
    void testOrderItemSubtotal();
    void testOrderCalculateTotal();
    void testOrderStatusEnum();
    void testAddItem();
};

void TestOrder::testOrderItemSubtotal()
{
    OrderItem item(0, 0, 5, 3, 299.0);
    QCOMPARE(item.subtotal(), 897.0);
}

void TestOrder::testOrderCalculateTotal()
{
    Order order;
    order.addItem(OrderItem(0, 0, 1, 2, 100.0));
    order.addItem(OrderItem(0, 0, 2, 1, 50.0));
    QCOMPARE(order.calculateTotal(), 250.0);
}

void TestOrder::testOrderStatusEnum()
{
    QCOMPARE(static_cast<int>(OrderStatus::PENDING), 0);
    QCOMPARE(static_cast<int>(OrderStatus::CONFIRMED), 1);
    QCOMPARE(static_cast<int>(OrderStatus::SHIPPED), 2);
    QCOMPARE(static_cast<int>(OrderStatus::CANCELLED), 3);
}

void TestOrder::testAddItem()
{
    Order order;
    order.addItem(OrderItem(0, 0, 10, 5, 20.0));
    QCOMPARE(order.items().size(), 1ul);
    order.addItem(OrderItem(0, 0, 11, 3, 15.0));
    QCOMPARE(order.items().size(), 2ul);
}

#include "test_order.moc"
