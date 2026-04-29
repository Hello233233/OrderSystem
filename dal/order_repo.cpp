#include "order_repo.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

OrderRepo::OrderRepo(QSqlDatabase& db) : m_db(db) {}

std::vector<OrderItem> OrderRepo::loadItems(int orderId)
{
    std::vector<OrderItem> items;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, order_id, product_id, quantity, unit_price FROM order_items WHERE order_id = :oid");
    q.bindValue(":oid", orderId);
    q.exec();
    while (q.next()) {
        items.emplace_back(q.value(0).toInt(), q.value(1).toInt(),
                           q.value(2).toInt(), q.value(3).toInt(),
                           q.value(4).toDouble());
    }
    return items;
}

std::vector<Order> OrderRepo::findByUserId(int userId)
{
    std::vector<Order> result;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, user_id, order_date, status, total FROM orders WHERE user_id = :uid ORDER BY id DESC");
    q.bindValue(":uid", userId);
    q.exec();
    while (q.next()) {
        Order o(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toString(),
                static_cast<OrderStatus>(q.value(3).toInt()), q.value(4).toDouble());
        o.setItems(loadItems(o.orderId()));
        result.push_back(o);
    }
    return result;
}

std::optional<Order> OrderRepo::findById(int id)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, user_id, order_date, status, total FROM orders WHERE id = :id");
    q.bindValue(":id", id);
    if (q.exec() && q.next()) {
        Order o(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toString(),
                static_cast<OrderStatus>(q.value(3).toInt()), q.value(4).toDouble());
        o.setItems(loadItems(o.orderId()));
        return o;
    }
    return std::nullopt;
}

std::vector<Order> OrderRepo::getAll()
{
    std::vector<Order> result;
    QSqlQuery q(m_db);
    q.exec("SELECT id, user_id, order_date, status, total FROM orders ORDER BY id DESC");
    while (q.next()) {
        Order o(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toString(),
                static_cast<OrderStatus>(q.value(3).toInt()), q.value(4).toDouble());
        o.setItems(loadItems(o.orderId()));
        result.push_back(o);
    }
    return result;
}

bool OrderRepo::insert(Order& order)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO orders (user_id, order_date, status, total) VALUES (:uid, :date, :st, :total)");
    q.bindValue(":uid", order.userId());
    q.bindValue(":date", order.orderDate());
    q.bindValue(":st", order.statusInt());
    q.bindValue(":total", order.total());
    if (!q.exec()) {
        qWarning() << "OrderRepo::insert order failed:" << q.lastError().text();
        return false;
    }
    int orderId = q.lastInsertId().toInt();
    order.setOrderId(orderId);

    for (auto& item : order.items()) {
        QSqlQuery qi(m_db);
        qi.prepare("INSERT INTO order_items (order_id, product_id, quantity, unit_price) "
                    "VALUES (:oid, :pid, :qty, :up)");
        qi.bindValue(":oid", orderId);
        qi.bindValue(":pid", item.productId());
        qi.bindValue(":qty", item.quantity());
        qi.bindValue(":up", item.unitPrice());
        if (!qi.exec()) {
            qWarning() << "OrderRepo::insert item failed:" << qi.lastError().text();
            return false;
        }
        item.setId(qi.lastInsertId().toInt());
    }
    return true;
}

bool OrderRepo::updateStatus(int orderId, OrderStatus status)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE orders SET status = :st WHERE id = :id");
    q.bindValue(":st", static_cast<int>(status));
    q.bindValue(":id", orderId);
    if (!q.exec()) {
        qWarning() << "OrderRepo::updateStatus failed:" << q.lastError().text();
        return false;
    }
    return true;
}
