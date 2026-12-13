#ifndef DELIVERY_STORAGE_H
#define DELIVERY_STORAGE_H

#include "delivery_system.h"
#include <string>

namespace delivery {

/**
 * @brief Save and load delivery data from a file.
 */
class Storage {
public:
    /**
     * @brief Get path for user data file.
     * @return Path to the local user data file.
     */
    static std::string userDataPath();

    /**
     * @brief Read delivery data from a file.
     * @param path File path.
     * @param system System where data will be loaded.
     * @return True if file was read good.
     */
    static bool load(
        const std::string& path,
        DeliverySystem& system
    );

    /**
     * @brief Save delivery data to a file.
     * @param path File path.
     * @param system System with data to save.
     * @return True if data was saved good.
     */
    static bool save(
        const std::string& path,
        const DeliverySystem& system
    );
};

} // namespace delivery

#endif
