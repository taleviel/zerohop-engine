#ifndef ZEROHOP_CONFIG_HPP
#define ZEROHOP_CONFIG_HPP

#include <cstddef>

namespace zerohop {

// 64-byte cache-line constant for false-sharing mitigation in lock-free
// structures.
inline constexpr std::size_t kCacheLineBytes = 64;

// 32-byte alignment constant matching 256-bit YMM registers used by AVX2
// loads/stores.
inline constexpr std::size_t kAvx2AlignmentBytes = 32;

// Compile-time AVX2 availability flag propagated from CMake target definitions.
#if defined(ZEROHOP_HAS_AVX2)
inline constexpr bool kCompileTimeAvx2Enabled = true;
#else
inline constexpr bool kCompileTimeAvx2Enabled = false;
#endif

} // namespace zerohop

#endif // ZEROHOP_CONFIG_HPP
