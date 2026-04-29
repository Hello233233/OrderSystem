#include "order.h"

Order::Order(int id, int userId, const QString& orderDate,
             OrderStatus status, double total)
    : m_orderId(id), m_userId(userId), m_orderDate(orderDate),
      m_status(status), m_total(total)
{
}

double Order::calculateTotal() const
{
    double sum = 0.0;
    for (const auto& item : m_items) {
        sum += item.subtotal();
    }
    return sum;
}
