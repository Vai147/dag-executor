#ifndef DAG_VERSION_HPP
#define DAG_VERSION_HPP

#include <string_view>

namespace dag {

/// Returns the library semantic version, e.g. "0.1.0".
[[nodiscard]] std::string_view version() noexcept;

}  // namespace dag

#endif  // DAG_VERSION_HPP
