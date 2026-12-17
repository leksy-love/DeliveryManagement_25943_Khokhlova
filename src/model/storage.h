#ifndef DELIVERY_STORAGE_H
#define DELIVERY_STORAGE_H
#include "delivery_system.h"
#include <string>
namespace delivery {
/** @brief Saves delivery data to a file and loads it back.
 * The class writes DELIVERY_DATA_V2 (including courier transport types) and
 * remains able to read older DELIVERY_DATA_V1 files. It validates data before
 * changing the current system.
 */
class Storage {
public:
    /** @brief Gets the path to the user's local data file inside the project data folder.
     * The directory is created when needed.
     * @return Full path to data/user_data.txt.
     */
    static std::string userDataPath();
    /** @brief Gets the path for the editable demo session in the project data folder.
     * This file is separate from the read-only demo template and personal data.
     * @return Full path to data/demo_session.txt.
     */
    static std::string demoDataPath();
    /** @brief Gets the path to the read-only demo fixture bundled with the project.
     * @return Path to data/demo_data.txt.
     */
    static std::string bundledDemoDataPath();
    /** @brief Loads orders and couriers from a file.
     * Data is first read into a temporary system. The given system changes
     * only if the complete file is valid.
     * @param path Path to the file.
     * @param system System that receives the loaded data.
     * Both V1 and V2 formats are supported; V1 couriers default to Bicycle.
     * @return true if loading succeeds; false if file is missing or invalid.
     */
    static bool load(const std::string& path, DeliverySystem& system);
    /** @brief Saves all orders and couriers to a file.
     * The method writes a temporary file and then moves it to the target path.
     * @param path Path where data must be saved.
     * @param system System with data to save.
     * The current V2 format stores the transport type of each courier.
     * @return true if saving succeeds; otherwise false.
     */
    static bool save(const std::string& path, const DeliverySystem& system);
};
}
#endif
