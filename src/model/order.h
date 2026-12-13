#ifndef DELIVERY_ORDER_H
#define DELIVERY_ORDER_H
#include <string>
namespace delivery {
/** @brief Shows the current state of a delivery order.
 * The order starts in WaitingForCourier. After assignment it becomes
 * CourierAssigned, then InTransit, and finally Delivered.
 */
enum class OrderStatus { WaitingForCourier, CourierAssigned, InTransit, Delivered };
/** @brief Stores all information about one delivery order.
 * The class keeps the ID, customer, address, contents, status and courier ID.
 * It provides methods to read this data and update the courier or status.
 */
class Order {
public:
    /** @brief Creates a new order with no courier assigned.
     * @param id Unique ID of this order.
     * @param customerName Name of the customer.
     * @param address Place where the order must be delivered.
     * @param contents Text that describes the ordered items.
     */
    Order(int id, const std::string& customerName, const std::string& address,
          const std::string& contents);
    /** @brief Gets the order ID. @return ID of this order. */
    int getId() const;
    /** @brief Gets the customer name. @return Name of the customer. */
    const std::string& getCustomerName() const;
    /** @brief Gets the delivery address. @return Delivery address. */
    const std::string& getAddress() const;
    /** @brief Gets the order contents. @return Text with the ordered items. */
    const std::string& getContents() const;
    /** @brief Gets the current status. @return Current OrderStatus value. */
    OrderStatus getStatus() const;
    /** @brief Gets the assigned courier ID.
     * @return Courier ID, or -1 when no courier is assigned.
     */
    int getCourierId() const;
    /** @brief Assigns a courier and changes status to CourierAssigned.
     * @param courierId ID of the courier for this order.
     */
    void assignCourier(int courierId);
    /** @brief Sets the status value stored in this order.
     * DeliverySystem checks the allowed status sequence before this call.
     * @param status New status for the order.
     */
    void setStatus(OrderStatus status);
private:
    int id_; /**< Unique ID of the order. */
    std::string customerName_; /**< Name of the customer. */
    std::string address_; /**< Delivery address. */
    std::string contents_; /**< Description of the ordered items. */
    OrderStatus status_; /**< Current delivery status. */
    int courierId_; /**< Assigned courier ID, or -1 if not assigned. */
};
/** @brief Converts an order status to readable text.
 * @param status Status value to convert.
 * @return Text name of the status.
 */
const char* statusToString(OrderStatus status);
}
#endif
