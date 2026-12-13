#ifndef DELIVERY_ORDER_H
#define DELIVERY_ORDER_H

#include <string>

namespace delivery {

/**
 * @brief All possible order statuses.
 */
enum class OrderStatus {
    WaitingForCourier,
    CourierAssigned,
    InTransit,
    Delivered
};

/**
 * @brief Store information about one delivery order.
 */
class Order {
public:
    /**
     * @brief Make a new order. New order waits for a courier.
     * @param id Order ID.
     * @param customerName Name of the customer.
     * @param address Delivery address.
     * @param contents What customer ordered.
     */
    Order(int id, const std::string& customerName, const std::string& address,
          const std::string& contents);

    /** @brief Get order ID. */
    int getId() const;
    /** @brief Get customer name. */
    const std::string& getCustomerName() const;
    /** @brief Get delivery address. */
    const std::string& getAddress() const;
    /** @brief Get order contents. */
    const std::string& getContents() const;
    /** @brief Get current order status. */
    OrderStatus getStatus() const;
    /** @brief Get courier ID. -1 means no courier. */
    int getCourierId() const;

    /**
     * @brief Set courier for this order.
     * @param courierId ID of the courier.
     */
    void assignCourier(int courierId);
    /**
     * @brief Set new order status.
     * @param status New status.
     */
    void setStatus(OrderStatus status);

private:
    int id_;
    std::string customerName_;
    std::string address_;
    std::string contents_;
    OrderStatus status_;
    int courierId_;
};

/**
 * @brief Convert order status to a text.
 * @param status Status to convert.
 * @return Text with status name.
 */
const char* statusToString(OrderStatus status);

} // namespace delivery

#endif // DELIVERY_ORDER_H
