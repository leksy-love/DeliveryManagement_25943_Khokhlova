#include "delivery_system.h"

#include <algorithm>

namespace delivery {

DeliverySystem::DeliverySystem() : nextOrderId_(1), nextCourierId_(1) {}

int DeliverySystem::addOrder(const std::string& customerName, const std::string& address,
                             const std::string& contents) {
    const int id = nextOrderId_++;
    orders_.emplace_back(id, customerName, address, contents);
    return id;
}

int DeliverySystem::addCourier(const std::string& name) {
    const int id = nextCourierId_++;
    couriers_.emplace_back(id, name);
    return id;
}

Order* DeliverySystem::findOrder(int orderId) {
    const auto it = std::find_if(orders_.begin(), orders_.end(),
        [orderId](const Order& order) { return order.getId() == orderId; });
    return it == orders_.end() ? nullptr : &(*it);
}

const Order* DeliverySystem::findOrder(int orderId) const {
    const auto it = std::find_if(orders_.begin(), orders_.end(),
        [orderId](const Order& order) { return order.getId() == orderId; });
    return it == orders_.end() ? nullptr : &(*it);
}

const Courier* DeliverySystem::findCourier(int courierId) const {
    const auto it = std::find_if(couriers_.begin(), couriers_.end(),
        [courierId](const Courier& courier) { return courier.getId() == courierId; });
    return it == couriers_.end() ? nullptr : &(*it);
}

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

const std::vector<Order>& DeliverySystem::getOrders() const { return orders_; }
const std::vector<Courier>& DeliverySystem::getCouriers() const { return couriers_; }

} // namespace delivery
