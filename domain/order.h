#pragma once
#include <QString>
#include <vector>
#include "order_status.h"
#include "order_item.h"

class Order {
public:
    Order() = default;
    Order(int id, int userId, const QString& orderDate,
          OrderStatus status, double total);

    int orderId() const { return m_orderId; }
    int userId() const { return m_userId; }
    QString orderDate() const { return m_orderDate; }
    OrderStatus status() const { return m_status; }
    double total() const { return m_total; }
    std::vector<OrderItem>& items() { return m_items; }
    const std::vector<OrderItem>& items() const { return m_items; }

    void setOrderId(int v) { m_orderId = v; }
    void setUserId(int v) { m_userId = v; }
    void setOrderDate(const QString& v) { m_orderDate = v; }
    void setStatus(OrderStatus v) { m_status = v; }
    void setTotal(double v) { m_total = v; }
    void setItems(const std::vector<OrderItem>& v) { m_items = v; }
    void addItem(const OrderItem& item) { m_items.push_back(item); }

    double calculateTotal() const;
    int statusInt() const { return static_cast<int>(m_status); }

private:
    int m_orderId = 0;
    int m_userId = 0;
    QString m_orderDate;
    OrderStatus m_status = OrderStatus::PENDING;
    double m_total = 0.0;
    std::vector<OrderItem> m_items;
};
