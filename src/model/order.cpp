#include "order.h"

namespace delivery {

Order::Order(int id, const std::string& customerName, const std::string& address,
             const std::string& contents)
    : id_(id), customerName_(customerName), address_(address), contents_(contents),
      status_(OrderStatus::WaitingForCourier), courierId_(-1) {}

int Order::getId() const { return id_; }
const std::string& Order::getCustomerName() const { return customerName_; }
const std::string& Order::getAddress() const { return address_; }
const std::string& Order::getContents() const { return contents_; }
OrderStatus Order::getStatus() const { return status_; }
int Order::getCourierId() const { return courierId_; }

void Order::assignCourier(int courierId) {
    courierId_ = courierId;
    status_ = OrderStatus::CourierAssigned;
}

void Order::setStatus(OrderStatus status) { status_ = status; }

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
