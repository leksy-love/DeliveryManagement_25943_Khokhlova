#include "courier.h"

namespace delivery {
namespace {

/** @brief Calculates travel time using a constant average speed.
 * @param distanceKm Distance in kilometres.
 * @param speedKmPerHour Assumed average speed in kilometres per hour.
 * @return Estimated travel time in minutes.
 */
double timeAtSpeed(double distanceKm, double speedKmPerHour) {
    if (distanceKm <= 0.0) {
        return 0.0;
    }
    return distanceKm / speedKmPerHour * 60.0;
}

} // namespace

const char* courierTypeToString(CourierType type) {
    switch (type) {
    case CourierType::Car: return "Car";
    case CourierType::Bicycle: return "Bicycle";
    case CourierType::Foot: return "On foot";
    }
    return "Unknown";
}

Courier::Courier(int id, const std::string& name)
    : id_(id), name_(name) {}

int Courier::getId() const { return id_; }

const std::string& Courier::getName() const { return name_; }

CarCourier::CarCourier(int id, const std::string& name)
    : Courier(id, name) {}

const char* CarCourier::getTypeName() const {
    return courierTypeToString(CourierType::Car);
}

CourierType CarCourier::getType() const { return CourierType::Car; }

double CarCourier::calculateDeliveryTime(double distanceKm) const {
    return timeAtSpeed(distanceKm, 40.0);
}

BikeCourier::BikeCourier(int id, const std::string& name)
    : Courier(id, name) {}

const char* BikeCourier::getTypeName() const {
    return courierTypeToString(CourierType::Bicycle);
}

CourierType BikeCourier::getType() const { return CourierType::Bicycle; }

double BikeCourier::calculateDeliveryTime(double distanceKm) const {
    return timeAtSpeed(distanceKm, 15.0);
}

FootCourier::FootCourier(int id, const std::string& name)
    : Courier(id, name) {}

const char* FootCourier::getTypeName() const {
    return courierTypeToString(CourierType::Foot);
}

CourierType FootCourier::getType() const { return CourierType::Foot; }

double FootCourier::calculateDeliveryTime(double distanceKm) const {
    return timeAtSpeed(distanceKm, 5.0);
}

} // namespace delivery
