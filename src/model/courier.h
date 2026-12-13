#ifndef DELIVERY_COURIER_H
#define DELIVERY_COURIER_H
#include <string>
namespace delivery {
/** @brief Stores basic information about one courier.
 * The class keeps the courier ID and name. DeliverySystem uses this data
 * to find couriers and check if they can take a new order.
 */
class Courier {
public:
    /** @brief Creates a courier.
     * @param id Unique ID of the courier.
     * @param name Name of the courier.
     */
    Courier(int id, const std::string& name);
    /** @brief Gets the courier ID. @return ID of this courier. */
    int getId() const;
    /** @brief Gets the courier name. @return Name of this courier. */
    const std::string& getName() const;
private:
    int id_; /**< Unique ID of the courier. */
    std::string name_; /**< Name of the courier. */
};
}
#endif
