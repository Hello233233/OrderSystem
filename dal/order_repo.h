#pragma once
#include <QSqlDatabase>
#include <vector>
#include <optional>
#include "domain/order.h"
#include "domain/order_item.h"

class OrderRepo {
public:
    explicit OrderRepo(QSqlDatabase& db);

    std::vector<Order> findByUserId(int userId);
    std::optional<Order> findById(int id);
    std::vector<Order> getAll();
    bool insert(Order& order);
    bool updateStatus(int orderId, OrderStatus status);

private:
    std::vector<OrderItem> loadItems(int orderId);
    QSqlDatabase& m_db;
};
