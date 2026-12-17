#ifndef DELIVERY_SYSTEM_H
#define DELIVERY_SYSTEM_H
#include "courier.h"
#include "order.h"
#include <memory>
#include <string>
#include <vector>
namespace delivery {
/** @brief Manages all orders, couriers and delivery rules.
 * This is the main part of the application logic. It creates orders and
 * couriers, assigns free couriers and checks changes of order status.
 */
class DeliverySystem {
public:
    /** @brief Creates an empty system. Both next ID values start at 1. */
    DeliverySystem();
    /** @brief Adds a new order to the system.
     * The new order gets an ID and starts in WaitingForCourier status.
     * @param customerName Name of the customer.
     * @param address Address for delivery.
     * @param contents Description of the ordered items.
     * @return ID of the new order.
     */
    int addOrder(const std::string& customerName, const std::string& address,
                 const std::string& contents);
    /** @brief Adds a new courier to the system.
     * @param name Name of the new courier.
     * @param type Transport type used to create the derived courier object.
     * @return ID of the new courier.
     */
    int addCourier(const std::string& name,
                   CourierType type = CourierType::Bicycle);
    /** @brief Assigns a courier to an order.
     * The order must be waiting and have no courier. The courier must exist
     * and must not have another active order.
     * @param orderId ID of the order.
     * @param courierId ID of the courier.
     * @return true if assignment succeeds; false if it is not allowed.
     */
    bool assignCourier(int orderId, int courierId);
    /** @brief Changes the status of an order.
     * Allowed steps are CourierAssigned to InTransit and InTransit to Delivered.
     * @param orderId ID of the order.
     * @param status New status.
     * @return true if changed; false if the order is missing or step is invalid.
     */
    bool updateOrderStatus(int orderId, OrderStatus status);
    /** @brief Checks if a courier can take a new order.
     * A courier must exist and have no order that is not delivered.
     * @param courierId ID of the courier.
     * @return true if the courier is available.
     */
    bool isCourierAvailable(int courierId) const;
    /** @brief Gets all orders. @return Constant reference to the order list. */
    const std::vector<Order>& getOrders() const;
    /** @brief Gets all couriers.
     * @return Constant reference to polymorphic courier pointers.
     */
    const std::vector<std::shared_ptr<Courier>>& getCouriers() const;
private:
    /** @brief Finds an order that can be changed.
     * @param orderId ID of the order.
     * @return Pointer to the order, or nullptr if not found.
     */
    Order* findOrder(int orderId);
    /** @brief Finds an order for read-only access.
     * @param orderId ID of the order.
     * @return Constant pointer to the order, or nullptr if not found.
     */
    const Order* findOrder(int orderId) const;
    /** @brief Finds a courier by ID.
     * @param courierId ID of the courier.
     * @return Constant pointer to the courier, or nullptr if not found.
     */
    const Courier* findCourier(int courierId) const;
    std::vector<Order> orders_; /**< All orders in the system. */
    std::vector<std::shared_ptr<Courier>> couriers_; /**< Polymorphic courier objects. */
    int nextOrderId_; /**< ID for the next new order. */
    int nextCourierId_; /**< ID for the next new courier. */
};
}
#endif
