#ifndef DELIVERY_SYSTEM_H
#define DELIVERY_SYSTEM_H

#include "courier.h"
#include "order.h"

#include <string>
#include <vector>

namespace delivery {

/**
 * @brief Main class for orders and couriers.
 */
class DeliverySystem {
public:
    /** @brief Create empty delivery system. */
    DeliverySystem();

    /**
     * @brief Add new order to the system.
     * @param customerName Customer name.
     * @param address Delivery address.
     * @param contents Order contents.
     * @return New order ID.
     */
    int addOrder(const std::string& customerName, const std::string& address,
                 const std::string& contents);
    /**
     * @brief Add new courier to the system.
     * @param name Courier name.
     * @return New courier ID.
     */
    int addCourier(const std::string& name);

    /**
     * @brief Give a courier to an order.
     * A courier can have only one active order. An order can be assigned one time.
     * @param orderId Order ID.
     * @param courierId Courier ID.
     * @return True if assignment was done.
     */
    bool assignCourier(int orderId, int courierId);

    /**
     * @brief Change order status.
     * Status must go from assigned to in transit, then delivered.
     * @param orderId Order ID.
     * @param status New status.
     * @return True if status was changed.
     */
    bool updateOrderStatus(int orderId, OrderStatus status);

    /**
     * @brief Check if courier can take a new order.
     * @param courierId Courier ID.
     * @return True if courier is available.
     */
    bool isCourierAvailable(int courierId) const;
    /** @brief Get all orders. */
    const std::vector<Order>& getOrders() const;
    /** @brief Get all couriers. */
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
