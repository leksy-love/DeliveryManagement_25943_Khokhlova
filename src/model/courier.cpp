#include "courier.h"

namespace delivery {

Courier::Courier(int id, const std::string& name) : id_(id), name_(name) {}
int Courier::getId() const { return id_; }
const std::string& Courier::getName() const { return name_; }

} // namespace delivery
