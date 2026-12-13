#include "delivery_system.h"

#include <algorithm>

namespace delivery {

/** @brief Create system with first IDs set to 1. */
DeliverySystem::DeliverySystem() : nextOrderId_(1), nextCourierId_(1) {}

/** @brief Add an order and return its new ID. */
int DeliverySystem::addOrder(const std::string& customerName, const std::string& address,
                             const std::string& contents) {
    const int id = nextOrderId_++;
    orders_.emplace_back(id, customerName, address, contents);
    return id;
}

/** @brief Add a courier and return its new ID. */
int DeliverySystem::addCourier(const std::string& name) {
    const int id = nextCourierId_++;
    couriers_.emplace_back(id, name);
    return id;
}

/** @brief Find order by ID. Return null if not found. */
Order* DeliverySystem::findOrder(int orderId) {
    const auto it = std::find_if(orders_.begin(), orders_.end(),
        [orderId](const Order& order) { return order.getId() == orderId; });
    return it == orders_.end() ? nullptr : &(*it);
}

/** @brief Find order by ID without changing it. */
const Order* DeliverySystem::findOrder(int orderId) const {
    const auto it = std::find_if(orders_.begin(), orders_.end(),
        [orderId](const Order& order) { return order.getId() == orderId; });
    return it == orders_.end() ? nullptr : &(*it);
}

/** @brief Find courier by ID. */
const Courier* DeliverySystem::findCourier(int courierId) const {
    const auto it = std::find_if(couriers_.begin(), couriers_.end(),
        [courierId](const Courier& courier) { return courier.getId() == courierId; });
    return it == couriers_.end() ? nullptr : &(*it);
}

/** @brief Check if courier has no active order. */
bool DeliverySystem::isCourierAvailable(int courierId) const {
    if (findCourier(courierId) == nullptr) {
        return false;
    }

    return std::none_of(orders_.begin(), orders_.end(),
        [courierId](const Order& order) {
            return order.getCourierId() == courierId &&
                   order.getStatus() != OrderStatus::Delivered;
        });
}

/** @brief Assign courier to order when both are free. */
bool DeliverySystem::assignCourier(int orderId, int courierId) {
    Order* order = findOrder(orderId);
    if (order == nullptr ||
        order->getStatus() != OrderStatus::WaitingForCourier ||
        order->getCourierId() != -1 ||
        !isCourierAvailable(courierId)) {
        return false;
    }

    order->assignCourier(courierId);
    return true;
}

/** @brief Change status only in correct order. */
bool DeliverySystem::updateOrderStatus(int orderId, OrderStatus status) {
    Order* order = findOrder(orderId);
    if (order == nullptr) {
        return false;
    }

    const OrderStatus current = order->getStatus();
    const bool validTransition =
        (current == OrderStatus::CourierAssigned && status == OrderStatus::InTransit) ||
        (current == OrderStatus::InTransit && status == OrderStatus::Delivered);

    if (!validTransition) {
        return false;
    }

    order->setStatus(status);
    return true;
}

/** @brief Return all orders. */
const std::vector<Order>& DeliverySystem::getOrders() const { return orders_; }
/** @brief Return all couriers. */
const std::vector<Courier>& DeliverySystem::getCouriers() const { return couriers_; }

} // namespace delivery
