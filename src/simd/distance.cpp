#include "zerohop/simd/distance.hpp"

#include "zerohop/version.hpp"

#include <cassert>
#include <cmath>
#include <cstddef>

#if defined(ZEROHOP_HAS_AVX2)
#include <immintrin.h>
#endif

namespace zerohop::simd {
namespace {

[[nodiscard]] float l2_squared_avx2_impl(std::span<const float> a,
                                         std::span<const float> b) noexcept {
#if defined(ZEROHOP_HAS_AVX2)
  const std::size_t size = a.size();
  std::size_t i = 0;
  __m256 sum0 = _mm256_setzero_ps();
  __m256 sum1 = _mm256_setzero_ps();
  __m256 sum2 = _mm256_setzero_ps();
  __m256 sum3 = _mm256_setzero_ps();

  for (; size - i >= 32; i += 32) {
    const __m256 diff0 = _mm256_sub_ps(_mm256_loadu_ps(a.data() + i),
                                       _mm256_loadu_ps(b.data() + i));
    const __m256 diff1 = _mm256_sub_ps(_mm256_loadu_ps(a.data() + i + 8),
                                       _mm256_loadu_ps(b.data() + i + 8));
    const __m256 diff2 = _mm256_sub_ps(_mm256_loadu_ps(a.data() + i + 16),
                                       _mm256_loadu_ps(b.data() + i + 16));
    const __m256 diff3 = _mm256_sub_ps(_mm256_loadu_ps(a.data() + i + 24),
                                       _mm256_loadu_ps(b.data() + i + 24));
    sum0 = _mm256_fmadd_ps(diff0, diff0, sum0);
    sum1 = _mm256_fmadd_ps(diff1, diff1, sum1);
    sum2 = _mm256_fmadd_ps(diff2, diff2, sum2);
    sum3 = _mm256_fmadd_ps(diff3, diff3, sum3);
  }

  for (; size - i >= 8; i += 8) {
    const __m256 diff = _mm256_sub_ps(_mm256_loadu_ps(a.data() + i),
                                      _mm256_loadu_ps(b.data() + i));
    sum0 = _mm256_fmadd_ps(diff, diff, sum0);
  }

  const __m256 total =
      _mm256_add_ps(_mm256_add_ps(sum0, sum1), _mm256_add_ps(sum2, sum3));
  alignas(32) float lanes[8];
  _mm256_store_ps(lanes, total);
  float result = 0.0F;
  for (const float lane : lanes) {
    result += lane;
  }
  for (; i < size; ++i) {
    const float difference = a[i] - b[i];
    result += difference * difference;
  }
  return result;
#else
  return l2_squared_scalar(a, b);
#endif
}

[[nodiscard]] float inner_product_avx2_impl(std::span<const float> a,
                                            std::span<const float> b) noexcept {
#if defined(ZEROHOP_HAS_AVX2)
  const std::size_t size = a.size();
  std::size_t i = 0;
  __m256 sum0 = _mm256_setzero_ps();
  __m256 sum1 = _mm256_setzero_ps();
  __m256 sum2 = _mm256_setzero_ps();
  __m256 sum3 = _mm256_setzero_ps();

  for (; size - i >= 32; i += 32) {
    sum0 = _mm256_fmadd_ps(_mm256_loadu_ps(a.data() + i),
                           _mm256_loadu_ps(b.data() + i), sum0);
    sum1 = _mm256_fmadd_ps(_mm256_loadu_ps(a.data() + i + 8),
                           _mm256_loadu_ps(b.data() + i + 8), sum1);
    sum2 = _mm256_fmadd_ps(_mm256_loadu_ps(a.data() + i + 16),
                           _mm256_loadu_ps(b.data() + i + 16), sum2);
    sum3 = _mm256_fmadd_ps(_mm256_loadu_ps(a.data() + i + 24),
                           _mm256_loadu_ps(b.data() + i + 24), sum3);
  }

  for (; size - i >= 8; i += 8) {
    sum0 = _mm256_fmadd_ps(_mm256_loadu_ps(a.data() + i),
                           _mm256_loadu_ps(b.data() + i), sum0);
  }

  const __m256 total =
      _mm256_add_ps(_mm256_add_ps(sum0, sum1), _mm256_add_ps(sum2, sum3));
  alignas(32) float lanes[8];
  _mm256_store_ps(lanes, total);
  float result = 0.0F;
  for (const float lane : lanes) {
    result += lane;
  }
  for (; i < size; ++i) {
    result += a[i] * b[i];
  }
  return result;
#else
  return inner_product_scalar(a, b);
#endif
}

} // namespace

float l2_squared_scalar(std::span<const float> a,
                        std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  float result = 0.0F;
  for (std::size_t i = 0; i < a.size(); ++i) {
    const float difference = a[i] - b[i];
    result += difference * difference;
  }
  return result;
}

float inner_product_scalar(std::span<const float> a,
                           std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  float result = 0.0F;
  for (std::size_t i = 0; i < a.size(); ++i) {
    result += a[i] * b[i];
  }
  return result;
}

float l2_squared_avx2(std::span<const float> a,
                      std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  if (a.empty()) {
    return 0.0F;
  }
  if (simd_kernel_available()) {
    return l2_squared_avx2_impl(a, b);
  }
  return l2_squared_scalar(a, b);
}

float inner_product_avx2(std::span<const float> a,
                         std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  if (a.empty()) {
    return 0.0F;
  }
  if (simd_kernel_available()) {
    return inner_product_avx2_impl(a, b);
  }
  return inner_product_scalar(a, b);
}

float l2_squared(std::span<const float> a, std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  if (simd_kernel_available()) {
    return l2_squared_avx2_impl(a, b);
  }
  return l2_squared_scalar(a, b);
}

float inner_product(std::span<const float> a,
                    std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  if (simd_kernel_available()) {
    return inner_product_avx2_impl(a, b);
  }
  return inner_product_scalar(a, b);
}

float cosine_distance(std::span<const float> a,
                      std::span<const float> b) noexcept {
  assert(a.size() == b.size());
  if (a.empty()) {
    return 1.0F;
  }

  const float a_squared_norm = inner_product(a, a);
  const float b_squared_norm = inner_product(b, b);
  if (a_squared_norm == 0.0F || b_squared_norm == 0.0F) {
    return 1.0F;
  }

  const float denominator =
      std::sqrt(a_squared_norm) * std::sqrt(b_squared_norm);
  const float similarity = inner_product(a, b) / denominator;
  return 1.0F - std::fmax(-1.0F, std::fmin(1.0F, similarity));
}

} // namespace zerohop::simd
