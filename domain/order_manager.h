#pragma once
#include <optional>
#include <vector>
#include <utility>
#include "order.h"

class OrderRepo;
class ProductRepo;

class OrderManager {
public:
    OrderManager(OrderRepo& orderRepo, ProductRepo& productRepo);

    std::optional<Order> createOrder(int userId,
                                     const std::vector<std::pair<int, int>>& items);
    bool confirmOrder(int orderId);
    bool shipOrder(int orderId);
    bool cancelOrder(int orderId);

private:
    OrderRepo& m_orderRepo;
    ProductRepo& m_productRepo;
};
