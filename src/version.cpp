#include "dag/version.hpp"

#ifndef DAG_VERSION_STRING
#define DAG_VERSION_STRING "0.0.0"
#endif

namespace dag {

std::string_view version() noexcept { return DAG_VERSION_STRING; }

}  // namespace dag
