#include "order_manager.h"
#include "dal/order_repo.h"
#include "dal/product_repo.h"
#include <QDateTime>

OrderManager::OrderManager(OrderRepo& orderRepo, ProductRepo& productRepo)
    : m_orderRepo(orderRepo), m_productRepo(productRepo)
{
}

std::optional<Order> OrderManager::createOrder(int userId,
                                                const std::vector<std::pair<int, int>>& items)
{
    Order order;
    order.setUserId(userId);
    order.setOrderDate(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    order.setStatus(OrderStatus::PENDING);

    double total = 0.0;
    for (const auto& [productId, quantity] : items) {
        auto product = m_productRepo.findById(productId);
        if (!product.has_value())
            return std::nullopt;
        if (product->stock() < quantity)
            return std::nullopt;

        OrderItem item(0, 0, productId, quantity, product->price());
        order.addItem(item);
        total += item.subtotal();
    }
    order.setTotal(total);

    m_orderRepo.insert(order);
    for (const auto& [productId, quantity] : items) {
        auto product = m_productRepo.findById(productId);
        m_productRepo.updateStock(productId, product->stock() - quantity);
    }

    return order;
}

bool OrderManager::confirmOrder(int orderId)
{
    auto order = m_orderRepo.findById(orderId);
    if (!order.has_value() || order->status() != OrderStatus::PENDING)
        return false;
    return m_orderRepo.updateStatus(orderId, OrderStatus::CONFIRMED);
}

bool OrderManager::shipOrder(int orderId)
{
    auto order = m_orderRepo.findById(orderId);
    if (!order.has_value() || order->status() != OrderStatus::CONFIRMED)
        return false;
    return m_orderRepo.updateStatus(orderId, OrderStatus::SHIPPED);
}

bool OrderManager::cancelOrder(int orderId)
{
    auto order = m_orderRepo.findById(orderId);
    if (!order.has_value() || order->status() != OrderStatus::PENDING)
        return false;
    for (const auto& item : order->items()) {
        auto product = m_productRepo.findById(item.productId());
        if (product.has_value()) {
            m_productRepo.updateStock(item.productId(), product->stock() + item.quantity());
        }
    }
    return m_orderRepo.updateStatus(orderId, OrderStatus::CANCELLED);
}
