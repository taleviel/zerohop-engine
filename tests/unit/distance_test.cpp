#include "zerohop/simd/distance.hpp"

#include "zerohop/version.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <span>
#include <vector>

namespace {

[[nodiscard]] bool approximately_equal(float actual, float expected) noexcept {
  constexpr float kRelativeTolerance = 1.0e-5F;
  constexpr float kAbsoluteFloor = 1.0e-30F;
  const float scale = std::max(
      kAbsoluteFloor, std::max(std::fabs(actual), std::fabs(expected)));
  return std::fabs(actual - expected) <= kRelativeTolerance * scale;
}

[[nodiscard]] bool check_kernel_size(std::size_t size) {
  std::vector<float> a(size + 1);
  std::vector<float> b(size + 1);
  for (std::size_t i = 0; i < size + 1; ++i) {
    const float value = static_cast<float>((i * 17U) % 101U);
    a[i] = (value - 50.0F) / 19.0F;
    b[i] = (50.0F - value) / 23.0F;
  }

  const std::span<const float> a_span(a);
  const std::span<const float> b_span(b);
  const auto a_unaligned = a_span.subspan(1, size);
  const auto b_unaligned = b_span.subspan(1, size);
  const float scalar_l2 =
      zerohop::simd::l2_squared_scalar(a_unaligned, b_unaligned);
  const float scalar_dot =
      zerohop::simd::inner_product_scalar(a_unaligned, b_unaligned);

  if (!approximately_equal(zerohop::simd::l2_squared(a_unaligned, b_unaligned),
                           scalar_l2) ||
      !approximately_equal(
          zerohop::simd::inner_product(a_unaligned, b_unaligned), scalar_dot)) {
    std::cerr << "dispatch kernel mismatch at size " << size << '\n';
    return false;
  }

  if (zerohop::simd_kernel_available() &&
      (!approximately_equal(
           zerohop::simd::l2_squared_avx2(a_unaligned, b_unaligned),
           scalar_l2) ||
       !approximately_equal(
           zerohop::simd::inner_product_avx2(a_unaligned, b_unaligned),
           scalar_dot))) {
    std::cerr << "AVX2 kernel mismatch at size " << size << '\n';
    return false;
  }
  return true;
}

[[nodiscard]] bool check_edge_cases() {
  const std::span<const float> empty;
  if (zerohop::simd::l2_squared(empty, empty) != 0.0F ||
      zerohop::simd::inner_product(empty, empty) != 0.0F ||
      zerohop::simd::l2_squared_scalar(empty, empty) != 0.0F ||
      zerohop::simd::inner_product_scalar(empty, empty) != 0.0F ||
      zerohop::simd::l2_squared_avx2(empty, empty) != 0.0F ||
      zerohop::simd::inner_product_avx2(empty, empty) != 0.0F ||
      zerohop::simd::cosine_distance(empty, empty) != 1.0F) {
    std::cerr << "empty-span result mismatch\n";
    return false;
  }

  const float denormal = std::numeric_limits<float>::denorm_min();
  const float values_a[] = {-3.0F, denormal, -0.5F, 2.0F};
  const float values_b[] = {1.0F, denormal, 0.5F, -2.0F};
  const std::span<const float> a(values_a);
  const std::span<const float> b(values_b);
  if (!approximately_equal(zerohop::simd::l2_squared(a, b),
                           zerohop::simd::l2_squared_scalar(a, b)) ||
      !approximately_equal(zerohop::simd::inner_product(a, b),
                           zerohop::simd::inner_product_scalar(a, b))) {
    std::cerr << "negative/denormal input mismatch\n";
    return false;
  }

  const float zero_values[] = {0.0F, 0.0F, 0.0F};
  const float nonzero_values[] = {1.0F, -2.0F, 3.0F};
  const std::span<const float> zero(zero_values);
  const std::span<const float> nonzero(nonzero_values);
  if (zerohop::simd::cosine_distance(zero, nonzero) != 1.0F ||
      zerohop::simd::cosine_distance(nonzero, zero) != 1.0F ||
      zerohop::simd::cosine_distance(zero, zero) != 1.0F) {
    std::cerr << "zero-norm cosine result mismatch\n";
    return false;
  }

  if (std::fabs(zerohop::simd::cosine_distance(nonzero, nonzero)) > 1.0e-5F) {
    std::cerr << "identical-vector cosine result mismatch\n";
    return false;
  }
  return true;
}

} // namespace

int main() {
  constexpr std::size_t kSizes[] = {1, 7, 13, 31, 33, 384, 768, 1023, 1536};
  for (const std::size_t size : kSizes) {
    if (!check_kernel_size(size)) {
      return 1;
    }
  }
  return check_edge_cases() ? 0 : 1;
}
