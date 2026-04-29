#pragma once

class OrderItem {
public:
    OrderItem() = default;
    OrderItem(int id, int orderId, int productId, int quantity, double unitPrice);

    int id() const { return m_id; }
    int orderId() const { return m_orderId; }
    int productId() const { return m_productId; }
    int quantity() const { return m_quantity; }
    double unitPrice() const { return m_unitPrice; }
    double subtotal() const { return m_quantity * m_unitPrice; }

    void setId(int v) { m_id = v; }
    void setOrderId(int v) { m_orderId = v; }
    void setProductId(int v) { m_productId = v; }
    void setQuantity(int v) { m_quantity = v; }
    void setUnitPrice(double v) { m_unitPrice = v; }

private:
    int m_id = 0;
    int m_orderId = 0;
    int m_productId = 0;
    int m_quantity = 0;
    double m_unitPrice = 0.0;
};
