#include "courier.h"

namespace delivery {

/** @brief Create courier object. */
Courier::Courier(int id, const std::string& name) : id_(id), name_(name) {}
/** @brief Return courier ID. */
int Courier::getId() const { return id_; }
/** @brief Return courier name. */
const std::string& Courier::getName() const { return name_; }

}
