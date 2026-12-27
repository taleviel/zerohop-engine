cmake_minimum_required(VERSION 3.20)
project(zerohop_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ZEROHOP_ENABLE_AVX2 "Enable AVX2/FMA SIMD kernels on x86_64" ON)

# 1. SIMD Kernel Static Library (Leaf target: AVX2/FMA flags stay isolated here)
add_library(zerohop_simd STATIC
    src/core/simd_stub.cpp
    src/simd/distance.cpp
)

target_include_directories(zerohop_simd
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(zerohop_simd PRIVATE /W4 /WX /permissive-)
    if(ZEROHOP_ENABLE_AVX2 AND (CMAKE_SYSTEM_PROCESSOR MATCHES "AMD64|x86_64"))
        set_source_files_properties(src/simd/distance.cpp PROPERTIES
            COMPILE_OPTIONS /arch:AVX2
        )
        target_compile_definitions(zerohop_simd PUBLIC ZEROHOP_HAS_AVX2=1)
    endif()
else()
    target_compile_options(zerohop_simd PRIVATE -Wall -Wextra -Wpedantic -Werror)
    if(ZEROHOP_ENABLE_AVX2 AND (CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64"))
        set_source_files_properties(src/simd/distance.cpp PROPERTIES
            COMPILE_OPTIONS "-mavx2;-mfma"
        )
        target_compile_definitions(zerohop_simd PUBLIC ZEROHOP_HAS_AVX2=1)
    endif()
endif()

# 2. Core Engine Static Library (Links zerohop_simd cleanly without a cycle)
add_library(zerohop_core STATIC
    src/core/version.cpp
)

target_include_directories(zerohop_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(zerohop_core PRIVATE /W4 /WX /permissive-)
else()
    target_compile_options(zerohop_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

target_link_libraries(zerohop_core PUBLIC zerohop_simd)

# 3. CTest & Unit Tests
include(CTest)
if(BUILD_TESTING)
    add_executable(zerohop_smoke_test
        tests/unit/smoke_test.cpp
    )
    target_link_libraries(zerohop_smoke_test PRIVATE zerohop_core)
    if(MSVC)
        target_compile_options(zerohop_smoke_test PRIVATE /W4 /WX /permissive-)
    else()
        target_compile_options(zerohop_smoke_test PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
    add_test(NAME zerohop_smoke_test COMMAND zerohop_smoke_test)

    add_executable(zerohop_distance_test
        tests/unit/distance_test.cpp
    )
    target_link_libraries(zerohop_distance_test PRIVATE zerohop_simd)
    if(MSVC)
        target_compile_options(zerohop_distance_test PRIVATE /W4 /WX /permissive-)
    else()
        target_compile_options(zerohop_distance_test PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
    add_test(NAME zerohop_distance_test COMMAND zerohop_distance_test)
endif()
