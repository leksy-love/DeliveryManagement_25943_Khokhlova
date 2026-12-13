#include "order.h"

namespace delivery {

/** @brief Create order with waiting status. */
Order::Order(int id, const std::string& customerName, const std::string& address,
             const std::string& contents)
    : id_(id), customerName_(customerName), address_(address), contents_(contents),
      status_(OrderStatus::WaitingForCourier), courierId_(-1) {}

/** @brief Return order ID. */
int Order::getId() const { return id_; }
/** @brief Return customer name. */
const std::string& Order::getCustomerName() const { return customerName_; }
/** @brief Return delivery address. */
const std::string& Order::getAddress() const { return address_; }
/** @brief Return order contents. */
const std::string& Order::getContents() const { return contents_; }
/** @brief Return current status. */
OrderStatus Order::getStatus() const { return status_; }
/** @brief Return courier ID. */
int Order::getCourierId() const { return courierId_; }

/** @brief Set courier and assigned status. */
void Order::assignCourier(int courierId) {
    courierId_ = courierId;
    status_ = OrderStatus::CourierAssigned;
}

/** @brief Set order status. */
void Order::setStatus(OrderStatus status) { status_ = status; }

/** @brief Return status name as text. */
const char* statusToString(OrderStatus status) {
    switch (status) {
    case OrderStatus::WaitingForCourier: return "Waiting for courier";
    case OrderStatus::CourierAssigned: return "Courier assigned";
    case OrderStatus::InTransit: return "In transit";
    case OrderStatus::Delivered: return "Delivered";
    }
    return "Unknown";
}

} // namespace delivery
