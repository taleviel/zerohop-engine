#include "zerohop/version.hpp"

namespace zerohop {

// Provides a null-terminated C-string symbol to keep zerohop_core anchored as a
// linkable archive.
const char *version_c_str() noexcept { return version_string().data(); }

} // namespace zerohop
