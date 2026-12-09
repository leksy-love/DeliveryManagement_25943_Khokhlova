#ifndef DELIVERY_ORDER_H
#define DELIVERY_ORDER_H

#include <string>

namespace delivery {

enum class OrderStatus {
    WaitingForCourier,
    CourierAssigned,
    InTransit,
    Delivered
};

class Order {
public:
    Order(int id, const std::string& customerName, const std::string& address,
          const std::string& contents);

    int getId() const;
    const std::string& getCustomerName() const;
    const std::string& getAddress() const;
    const std::string& getContents() const;
    OrderStatus getStatus() const;
    int getCourierId() const;

    void assignCourier(int courierId);
    void setStatus(OrderStatus status);

private:
    int id_;
    std::string customerName_;
    std::string address_;
    std::string contents_;
    OrderStatus status_;
    int courierId_;
};

const char* statusToString(OrderStatus status);

} // namespace delivery

#endif // DELIVERY_ORDER_H
