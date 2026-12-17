#ifndef DELIVERY_COURIER_H
#define DELIVERY_COURIER_H

#include <string>

namespace delivery {

/** @brief Available courier transport types.
 * The numeric values are stored in DELIVERY_DATA_V2 files.
 */
enum class CourierType {
    Car = 0,      /**< Courier delivers by car. */
    Bicycle = 1,  /**< Courier delivers by bicycle. */
    Foot = 2      /**< Courier delivers on foot. */
};

/** @brief Converts a courier type to a human-readable name.
 * @param type Transport type.
 * @return Display name of the transport type.
 */
const char* courierTypeToString(CourierType type);

/** @brief Abstract base class for all courier types.
 *
 * Stores common courier identity and defines a polymorphic interface for
 * estimating delivery time. Derived classes provide their own calculation.
 */
class Courier {
public:
    /** @brief Creates a courier with a unique ID and name.
     * @param id Unique courier identifier.
     * @param name Courier name.
     */
    Courier(int id, const std::string& name);

    /** @brief Virtual destructor for safe deletion through Courier pointers. */
    virtual ~Courier() = default;

    /** @brief Gets the courier ID. @return Unique courier identifier. */
    int getId() const;

    /** @brief Gets the courier name. @return Courier name. */
    const std::string& getName() const;

    /** @brief Gets the transport type label.
     * @return Human-readable type name.
     */
    virtual const char* getTypeName() const = 0;

    /** @brief Gets the stable enum value used by persistence.
     * @return Courier transport type.
     */
    virtual CourierType getType() const = 0;

    /** @brief Estimates delivery time for a given distance.
     * @param distanceKm Delivery distance in kilometres.
     * @return Estimated time in minutes, or 0 for a non-positive distance.
     */
    virtual double calculateDeliveryTime(double distanceKm) const = 0;

private:
    int id_; /**< Unique ID of the courier. */
    std::string name_; /**< Name of the courier. */
};

/** @brief Courier that performs deliveries by car.
 * Inherits common identity data and estimates time at an assumed average speed
 * of 40 km/h.
 */
class CarCourier : public Courier {
public:
    /** @brief Creates a car courier. @param id Courier ID. @param name Courier name. */
    CarCourier(int id, const std::string& name);
    /** @copydoc Courier::getTypeName */
    const char* getTypeName() const override;
    /** @copydoc Courier::getType */
    CourierType getType() const override;
    /** @copydoc Courier::calculateDeliveryTime */
    double calculateDeliveryTime(double distanceKm) const override;
};

/** @brief Courier that performs deliveries by bicycle.
 * Uses an assumed average speed of 15 km/h.
 */
class BikeCourier : public Courier {
public:
    /** @brief Creates a bicycle courier. @param id Courier ID. @param name Courier name. */
    BikeCourier(int id, const std::string& name);
    /** @copydoc Courier::getTypeName */
    const char* getTypeName() const override;
    /** @copydoc Courier::getType */
    CourierType getType() const override;
    /** @copydoc Courier::calculateDeliveryTime */
    double calculateDeliveryTime(double distanceKm) const override;
};

/** @brief Courier that performs deliveries on foot.
 * Uses an assumed average speed of 5 km/h.
 */
class FootCourier : public Courier {
public:
    /** @brief Creates a walking courier. @param id Courier ID. @param name Courier name. */
    FootCourier(int id, const std::string& name);
    /** @copydoc Courier::getTypeName */
    const char* getTypeName() const override;
    /** @copydoc Courier::getType */
    CourierType getType() const override;
    /** @copydoc Courier::calculateDeliveryTime */
    double calculateDeliveryTime(double distanceKm) const override;
};

} // namespace delivery

#endif
