#ifndef DELIVERY_STORAGE_H
#define DELIVERY_STORAGE_H
#include "delivery_system.h"
#include <string>
namespace delivery {
/** @brief Saves delivery data to a file and loads it back.
 * The class works with DeliverySystem and uses the DELIVERY_DATA_V1 text
 * format. It checks loaded records before changing the current system.
 */
class Storage {
public:
    /** @brief Gets the path to the local user data file.
     * On Windows it uses APPDATA. On other systems it uses the local share
     * folder in the home directory. The directory is created when needed.
     * @return Full path to user_data.txt.
     */
    static std::string userDataPath();
    /** @brief Loads orders and couriers from a file.
     * Data is first read into a temporary system. The given system changes
     * only if the complete file is valid.
     * @param path Path to the file.
     * @param system System that receives the loaded data.
     * @return true if loading succeeds; false if file is missing or invalid.
     */
    static bool load(const std::string& path, DeliverySystem& system);
    /** @brief Saves all orders and couriers to a file.
     * The method writes a temporary file and then moves it to the target path.
     * @param path Path where data must be saved.
     * @param system System with data to save.
     * @return true if saving succeeds; otherwise false.
     */
    static bool save(const std::string& path, const DeliverySystem& system);
};
}
#endif
