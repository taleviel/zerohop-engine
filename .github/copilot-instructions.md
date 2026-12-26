# C++ Repository Engineering Standards

## Project Structure & Build
- **Build System:** CMake (minimum 3.20) using out-of-source builds in `build/` with Ninja (`-G Ninja`).
- **Layout:** Public headers in `include/zerohop/`, implementation and private headers in `src/`, unit tests in `tests/`.
- **Build & Test Commands:**
  - Configure & Build (Debug): `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DZEROHOP_ENABLE_AVX2=ON && cmake --build build`
  - Configure & Build (Release): `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DZEROHOP_ENABLE_AVX2=ON && cmake --build build`
  - Run Tests: `ctest --test-dir build --output-on-failure`

## Language & Modern C++ Idioms
- **Standard:** Strictly target **C++20** (do not use C++23 features).
- **Ownership & Memory:** Prefer value semantics (stack allocation) by default. When heap allocation or polymorphism is required, use `std::unique_ptr` (`std::make_unique`) or `std::shared_ptr` (`std::make_shared`). Never use raw `new` or `delete`.
- **Non-Owning Views:** Pass read-only strings as `std::string_view` and contiguous buffers as `std::span` instead of `const std::string&` or raw pointer/length pairs.
- **Type & Const Safety:** Mark variables, parameters, and member functions `const` wherever possible. Use `[[nodiscard]]` on functions returning error states or computed values. Avoid C-style casts; use `static_cast` or `std::bit_cast`.
- **Error Handling:** Return `std::optional` for expected absence of values, and throw exceptions derived from `std::runtime_error` (or return explicit error enum codes on hot paths) for unrecoverable errors.

## Code Style & Header Hygiene
- **Headers:** Always use standard ISO include guards (`#ifndef ZEROHOP_<PATH>_HPP` / `#define ZEROHOP_<PATH>_HPP` / `#endif`). Never put `using namespace` directives in header files.
- **Dependencies:** Minimize header coupling by using forward declarations in `.hpp`/`.h` files and including full definitions in `.cpp` files.
- **Naming Conventions:** `PascalCase` for types/classes, `snake_case` for functions/variables, `m_` prefix for private member variables, and `kPascalCase` for constants.

## Code Generation & Completeness
- **No Stubs:** Always write full, working implementations for all new or modified functions. Never leave `// TODO` placeholders or omit function bodies.
- **Large Files:** When editing existing files over 300 lines, only output the modified functions with clear surrounding context rather than rewriting the entire file.

## Testing & Verification
- **Framework:** Write unit tests in `tests/` matching the project's existing test setup (`tests/unit/smoke_test.cpp`) and register them with CTest.
- **Coverage:** Every new public class, public function, or bug fix must include unit tests covering both normal paths and edge cases.
- **Warnings & Safety:** Code must compile cleanly under `-Wall -Wextra -Wpedantic` (GCC/Clang) or `/W4` (MSVC). Never use unsafe C functions (`strcpy`, `sprintf`, `memcpy` without bounds checks) or hardcode secrets/credentials.
