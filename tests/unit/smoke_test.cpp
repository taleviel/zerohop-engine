#include "zerohop/config.hpp"
#include "zerohop/version.hpp"

#include <iostream>
#include <string_view>

int main() {
  constexpr std::string_view version = zerohop::version_string();
  if (version != "0.1.0") {
    std::cerr << "smoke_test failed: unexpected version '" << version << "'\n";
    return 1;
  }

  // Invariant: any build advertising AVX2 kernels must enforce at least 32-byte
  // alignment.
  if (zerohop::simd_kernel_available() &&
      zerohop::simd_required_alignment() < zerohop::kAvx2AlignmentBytes) {
    std::cerr << "smoke_test failed: invalid AVX2 alignment\n";
    return 1;
  }

  return 0;
}
