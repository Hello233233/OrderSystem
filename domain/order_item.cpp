#include "order_item.h"

OrderItem::OrderItem(int id, int orderId, int productId, int quantity, double unitPrice)
    : m_id(id), m_orderId(orderId), m_productId(productId),
      m_quantity(quantity), m_unitPrice(unitPrice)
{
}
