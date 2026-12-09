#ifndef DELIVERY_COURIER_H
#define DELIVERY_COURIER_H

#include <string>

namespace delivery {

class Courier {
public:
    Courier(int id, const std::string& name);

    int getId() const;
    const std::string& getName() const;

private:
    int id_;
    std::string name_;
};

} // namespace delivery

#endif // DELIVERY_COURIER_H
