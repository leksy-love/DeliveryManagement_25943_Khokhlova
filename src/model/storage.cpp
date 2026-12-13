#include "storage.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

namespace delivery {

/** @brief Make and return path for user data file. */
std::string Storage::userDataPath() {
#ifdef _WIN32
    const char* base = std::getenv("APPDATA");
    std::filesystem::path dir = base ? base : ".";
    dir /= "DeliveryManagement";
#else
    const char* base = std::getenv("HOME");
    std::filesystem::path dir = base ? base : ".";
    dir /= ".local/share/DeliveryManagement";
#endif

    std::filesystem::create_directories(dir);
    return (dir / "user_data.txt").string();
}

/** @brief Write all system data to file. */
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

        out << "DELIVERY_DATA_V1\n";

        out << system.getCouriers().size() << '\n';

        for (const Courier& c : system.getCouriers()) {
            out << c.getId() << ' '
                << std::quoted(c.getName()) << '\n';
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

/** @brief Read data and put it into the system. */
bool Storage::load(
    const std::string& path,
    DeliverySystem& system
) {
    std::ifstream in(path);

    if (!in) return false;

    std::string header;

    if (!std::getline(in, header) ||
        header != "DELIVERY_DATA_V1") {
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
        std::string name;

        if (!(in >> id >> std::quoted(name)) ||
            id <= 0 || name.empty()) {
            return false;
        }

        if (loaded.addCourier(name) != id) {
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
