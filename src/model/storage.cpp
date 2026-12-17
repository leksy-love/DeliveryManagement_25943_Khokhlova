#include "storage.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

namespace delivery {

namespace {

std::filesystem::path projectDataDirectory() {
#ifdef DELIVERY_DATA_DIRECTORY
    const std::filesystem::path dir = DELIVERY_DATA_DIRECTORY;
#else
    const std::filesystem::path dir = "data";
#endif
    std::filesystem::create_directories(dir);
    return dir;
}

} // namespace

std::string Storage::userDataPath() {
    return (projectDataDirectory() / "user_data.txt").string();
}

std::string Storage::demoDataPath() {
    return (projectDataDirectory() / "demo_session.txt").string();
}

std::string Storage::bundledDemoDataPath() {
#ifdef DELIVERY_DEMO_DATA_FILE
    return DELIVERY_DEMO_DATA_FILE;
#else
    return (projectDataDirectory() / "demo_data.txt").string();
#endif
}

bool Storage::save(
    const std::string& path,
    const DeliverySystem& system
) {
    try {
        const std::filesystem::path target(path);

        if (!target.parent_path().empty()) {
            std::filesystem::create_directories(
                target.parent_path()
            );
        }

        const std::string temporary = path + ".tmp";

        std::ofstream out(temporary, std::ios::trunc);

        if (!out) return false;

        out << "DELIVERY_DATA_V2\n";

        out << system.getCouriers().size() << '\n';

        for (const auto& courier : system.getCouriers()) {
            if (!courier) return false;
            out << courier->getId() << ' '
                << std::quoted(courier->getName()) << ' '
                << static_cast<int>(courier->getType()) << '\n';
        }

        out << system.getOrders().size() << '\n';

        for (const Order& o : system.getOrders()) {
            out << o.getId() << ' '
                << std::quoted(o.getCustomerName()) << ' '
                << std::quoted(o.getAddress()) << ' '
                << std::quoted(o.getContents()) << ' '
                << static_cast<int>(o.getStatus()) << ' '
                << o.getCourierId() << '\n';
        }

        out.close();

        if (!out) return false;

        std::error_code ec;

        std::filesystem::rename(temporary, target, ec);

        if (ec) {
            std::filesystem::remove(target, ec);
            ec.clear();

            std::filesystem::rename(temporary, target, ec);
        }

        return !ec;

    } catch (...) {
        return false;
    }
}

bool Storage::load(
    const std::string& path,
    DeliverySystem& system
) {
    std::ifstream in(path);

    if (!in) return false;

    std::string header;

    if (!std::getline(in, header)) {
        return false;
    }
    const bool version1 = header == "DELIVERY_DATA_V1";
    const bool version2 = header == "DELIVERY_DATA_V2";
    if (!version1 && !version2) {
        return false;
    }

    std::size_t courierCount = 0;
    std::size_t orderCount = 0;

    if (!(in >> courierCount) || courierCount > 100000) {
        return false;
    }

    DeliverySystem loaded;

    for (std::size_t i = 0; i < courierCount; ++i) {
        int id;
        int typeValue = static_cast<int>(CourierType::Bicycle);
        std::string name;

        if (!(in >> id >> std::quoted(name)) ||
            (version2 && !(in >> typeValue)) ||
            id <= 0 || name.empty() ||
            typeValue < static_cast<int>(CourierType::Car) ||
            typeValue > static_cast<int>(CourierType::Foot)) {
            return false;
        }

        const CourierType type = static_cast<CourierType>(typeValue);
        if (loaded.addCourier(name, type) != id) {
            return false;
        }
    }

    if (!(in >> orderCount) || orderCount > 100000) {
        return false;
    }

    for (std::size_t i = 0; i < orderCount; ++i) {
        int id, status, courierId;
        std::string customer, address, contents;

        if (!(in >> id
                  >> std::quoted(customer)
                  >> std::quoted(address)
                  >> std::quoted(contents)
                  >> status
                  >> courierId) ||
            id <= 0 || status < 0 || status > 3) {
            return false;
        }

        if (loaded.addOrder(customer, address, contents) != id) {
            return false;
        }

        if (courierId >= 0) {
            if (!loaded.assignCourier(id, courierId)) {
                return false;
            }
        }

        if (status >= static_cast<int>(OrderStatus::InTransit)) {
            if (!loaded.updateOrderStatus(
                    id, OrderStatus::InTransit)) {
                return false;
            }
        }

        if (status == static_cast<int>(OrderStatus::Delivered)) {
            if (!loaded.updateOrderStatus(
                    id, OrderStatus::Delivered)) {
                return false;
            }
        }

        if (status == static_cast<int>(OrderStatus::CourierAssigned)
            && courierId < 0) {
            return false;
        }

        if (status == static_cast<int>(OrderStatus::WaitingForCourier)
            && courierId >= 0) {
            return false;
        }
    }

    std::string extra;

    if (in >> extra) return false;

    system = std::move(loaded);

    return true;
}

} // namespace delivery
