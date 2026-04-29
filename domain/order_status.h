// domain/order_status.h
#pragma once

enum class OrderStatus {
    PENDING   = 0,
    CONFIRMED = 1,
    SHIPPED   = 2,
    CANCELLED = 3
};
