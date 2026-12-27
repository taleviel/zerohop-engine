#include "zerohop/config.hpp"
#include "zerohop/version.hpp"

#include <cstddef>

#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
#include <intrin.h>
#elif defined(__i386__) || defined(__x86_64__)
#include <cpuid.h>
#endif

namespace zerohop {
namespace {

[[nodiscard]] bool runtime_avx2_fma_available() noexcept {
#if !defined(ZEROHOP_HAS_AVX2)
  return false;
#elif defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
  int registers[4] = {};
  __cpuid(registers, 0);
  if (registers[0] < 7) {
    return false;
  }
  __cpuidex(registers, 1, 0);
  constexpr int kOsxsaveBit = 1 << 27;
  constexpr int kAvxBit = 1 << 28;
  constexpr int kFmaBit = 1 << 12;
  if ((registers[2] & (kOsxsaveBit | kAvxBit | kFmaBit)) !=
      (kOsxsaveBit | kAvxBit | kFmaBit)) {
    return false;
  }
  const unsigned __int64 xcr0 = _xgetbv(0);
  if ((xcr0 & 0x6U) != 0x6U) {
    return false;
  }
  __cpuidex(registers, 7, 0);
  constexpr int kAvx2Bit = 1 << 5;
  return (registers[1] & kAvx2Bit) != 0;
#elif defined(__i386__) || defined(__x86_64__)
  unsigned int eax = 0;
  unsigned int ebx = 0;
  unsigned int ecx = 0;
  unsigned int edx = 0;
  if (__get_cpuid_max(0, nullptr) < 7 ||
      !__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
    return false;
  }
  constexpr unsigned int kOsxsaveBit = 1U << 27;
  constexpr unsigned int kAvxBit = 1U << 28;
  constexpr unsigned int kFmaBit = 1U << 12;
  if ((ecx & (kOsxsaveBit | kAvxBit | kFmaBit)) !=
      (kOsxsaveBit | kAvxBit | kFmaBit)) {
    return false;
  }
  unsigned int xcr0_low = 0;
  unsigned int xcr0_high = 0;
  __asm__ volatile("xgetbv" : "=a"(xcr0_low), "=d"(xcr0_high) : "c"(0));
  (void)xcr0_high;
  if ((xcr0_low & 0x6U) != 0x6U) {
    return false;
  }
  __cpuid_count(7, 0, eax, ebx, ecx, edx);
  constexpr unsigned int kAvx2Bit = 1U << 5;
  return (ebx & kAvx2Bit) != 0;
#else
  return false;
#endif
}

} // namespace

bool simd_kernel_available() noexcept {
  static const bool available = runtime_avx2_fma_available();
  return available;
}

std::size_t simd_required_alignment() noexcept {
  return simd_kernel_available() ? kAvx2AlignmentBytes : alignof(float);
}

} // namespace zerohop
