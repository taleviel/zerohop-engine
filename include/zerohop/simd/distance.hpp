#ifndef ZEROHOP_SIMD_DISTANCE_HPP
#define ZEROHOP_SIMD_DISTANCE_HPP

#include <span>

namespace zerohop::simd {

// All functions require a.size() == b.size(); this precondition is asserted
// in Debug builds. Empty spans produce 0.0f for the distance kernels.
[[nodiscard]] float l2_squared(std::span<const float> a,
                               std::span<const float> b) noexcept;
[[nodiscard]] float inner_product(std::span<const float> a,
                                  std::span<const float> b) noexcept;

// Returns 1.0f when either input has zero norm, including when both are zero
// (also for two empty spans).
[[nodiscard]] float cosine_distance(std::span<const float> a,
                                    std::span<const float> b) noexcept;

[[nodiscard]] float l2_squared_scalar(std::span<const float> a,
                                      std::span<const float> b) noexcept;
[[nodiscard]] float inner_product_scalar(std::span<const float> a,
                                         std::span<const float> b) noexcept;

// These explicit entry points fall back to scalar implementations when the
// library was built without AVX2/FMA support or the current CPU cannot use it.
[[nodiscard]] float l2_squared_avx2(std::span<const float> a,
                                    std::span<const float> b) noexcept;
[[nodiscard]] float inner_product_avx2(std::span<const float> a,
                                       std::span<const float> b) noexcept;

} // namespace zerohop::simd

#endif // ZEROHOP_SIMD_DISTANCE_HPP
