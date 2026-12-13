#ifndef DELIVERY_COURIER_H
#define DELIVERY_COURIER_H

#include <string>

namespace delivery {

/**
 * @brief Store basic courier data.
 */
class Courier {
public:
    /**
     * @brief Make a courier with ID and name.
     * @param id Courier ID.
     * @param name Courier name.
     */
    Courier(int id, const std::string& name);

    /** @brief Get courier ID. */
    int getId() const;
    /** @brief Get courier name. */
    const std::string& getName() const;

private:
    int id_;
    std::string name_;
};

} // namespace delivery

#endif // DELIVERY_COURIER_H
