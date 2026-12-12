#ifndef DELIVERY_STORAGE_H
#define DELIVERY_STORAGE_H

#include "delivery_system.h"
#include <string>

namespace delivery {

class Storage {
public:
    static std::string userDataPath();

    static bool load(
        const std::string& path,
        DeliverySystem& system
    );

    static bool save(
        const std::string& path,
        const DeliverySystem& system
    );
};

} // namespace delivery

#endif
