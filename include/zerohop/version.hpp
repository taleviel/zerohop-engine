#ifndef ZEROHOP_VERSION_HPP
#define ZEROHOP_VERSION_HPP

#include <cstddef>
#include <string_view>

namespace zerohop {

inline constexpr int kVersionMajor = 0;
inline constexpr int kVersionMinor = 1;
inline constexpr int kVersionPatch = 0;

[[nodiscard]] constexpr std::string_view version_string() noexcept {
  return "0.1.0";
}

[[nodiscard]] const char *version_c_str() noexcept;
[[nodiscard]] bool simd_kernel_available() noexcept;
[[nodiscard]] std::size_t simd_required_alignment() noexcept;

} // namespace zerohop

#endif // ZEROHOP_VERSION_HPP
