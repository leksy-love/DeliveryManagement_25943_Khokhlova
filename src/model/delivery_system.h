#ifndef DELIVERY_SYSTEM_H
#define DELIVERY_SYSTEM_H

#include "courier.h"
#include "order.h"

#include <string>
#include <vector>

namespace delivery {

class DeliverySystem {
public:
    DeliverySystem();

    int addOrder(const std::string& customerName, const std::string& address,
                 const std::string& contents);
    int addCourier(const std::string& name);

    // A courier can have only one active order. An order can be assigned only once.
    bool assignCourier(int orderId, int courierId);

    // Status changes must follow the delivery workflow.
    bool updateOrderStatus(int orderId, OrderStatus status);

    bool isCourierAvailable(int courierId) const;
    const std::vector<Order>& getOrders() const;
    const std::vector<Courier>& getCouriers() const;

private:
    Order* findOrder(int orderId);
    const Order* findOrder(int orderId) const;
    const Courier* findCourier(int courierId) const;

    std::vector<Order> orders_;
    std::vector<Courier> couriers_;
    int nextOrderId_;
    int nextCourierId_;
};

} // namespace delivery

#endif // DELIVERY_SYSTEM_H
