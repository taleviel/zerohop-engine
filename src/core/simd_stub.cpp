#include "zerohop/config.hpp"
#include "zerohop/version.hpp"

#include <cstddef>

namespace zerohop {

// Compile-time AVX2 capability query; will be superseded by runtime
// CPUID/OSXSAVE dispatch.
bool simd_kernel_available() noexcept { return kCompileTimeAvx2Enabled; }

// Enforces 32-byte YMM alignment when AVX2 is active, falling back to scalar
// float alignment.
std::size_t simd_required_alignment() noexcept {
  return kCompileTimeAvx2Enabled ? kAvx2AlignmentBytes : alignof(float);
}

} // namespace zerohop
