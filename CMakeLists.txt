
cmake_minimum_required(VERSION 3.20)

project(EdgeTrace
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)           # Compile using the C++20 standard
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # Requires the compiler to support C++20. It cant fallback on an older version
set(CMAKE_CXX_EXTENSIONS OFF)        # Disables compiler-specific language extensions and uses standard C++20 (e.g., -std=c++20 rather than -std=gnu++20).

add_executable(edgetrace            # Defines an executable target "edgetrace" built using app/main.cpp
    app/main.cpp
    src/event.cpp
    src/exporter.cpp
    src/normalizer.cpp
    src/parser.cpp
    src/filter.cpp
    src/config.cpp
    src/redactor.cpp
)

find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(edgetrace
    PRIVATE nlohmann_json::nlohmann_json
)

# Adds the project's include/ directory to the compiler's header search paths.
# - edgetrace: Target receiving this configuration.
# - PRIVATE: Applies only to this target, not targets that depend on it.
# - ${PROJECT_SOURCE_DIR}: Absolute path to the project's root directory.

target_include_directories(edgetrace      
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# Enable compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")       # Checks whether compiler is GCC(GNU) or Clang
    target_compile_options(edgetrace PRIVATE
        -Wall                                       # Common Warnings
        -Wextra                                     # Additional Warnings
        -Wpedantic                                  # Warnings about non-standard C++ constructs
    )
endif()
