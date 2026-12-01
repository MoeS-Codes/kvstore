cmake_minimum_required(VERSION 3.22)
project(kvstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++23, not -std=gnu++23
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets clangd (VS Code) understand the code

# Sanitizers, chosen by the preset: "address,undefined" or "thread".
# Applied to everything, including Catch2, so instrumented and plain code never mix.
set(KV_SANITIZERS "" CACHE STRING "Comma-separated -fsanitize= list, empty for none")
if(KV_SANITIZERS)
    add_compile_options(-fsanitize=${KV_SANITIZERS} -fno-omit-frame-pointer)
    add_link_options(-fsanitize=${KV_SANITIZERS})
endif()

# ---- Dependencies ----------------------------------------------------------

include(FetchContent)

# Catch2's TEST_CASE normally uses __COUNTER__, which Clang 22 flags as non-standard
# under -Wpedantic. This makes Catch2 use the standard __LINE__ instead.
set(CATCH_CONFIG_NO_COUNTER ON CACHE BOOL "Catch2: use __LINE__ instead of __COUNTER__")

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

# Treat Catch2's headers as system headers, so our strict warnings don't apply to its code
get_target_property(catch2_includes Catch2 INTERFACE_INCLUDE_DIRECTORIES)
set_target_properties(Catch2 PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${catch2_includes}")

# ---- Warnings (our code only, not Catch2) -----------------------------------

add_library(kv_warnings INTERFACE)
target_compile_options(kv_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Werror
)

# ---- The database engine: everything except main() --------------------------
# Add each new .cpp file you write to this list.

add_library(kv_core STATIC
    src/resp/resp_parser.cpp
)
target_include_directories(kv_core PUBLIC src)
target_link_libraries(kv_core PRIVATE kv_warnings)

# ---- The server program -------------------------------------------------------

add_executable(kvstore src/main.cpp)
target_link_libraries(kvstore PRIVATE kv_core kv_warnings)

# ---- Tests --------------------------------------------------------------------
# Add each new test file to this list.

add_executable(kv_tests
    tests/smoke_test.cpp
    tests/resp_parser_test.cpp
)
target_link_libraries(kv_tests PRIVATE kv_core kv_warnings Catch2::Catch2WithMain)

enable_testing()
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(kv_tests)
