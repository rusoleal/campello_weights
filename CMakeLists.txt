cmake_minimum_required(VERSION 3.22.1)

project(campello_weights VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_library(campello_weights STATIC
    src/json.cpp
    src/safetensors_reader.cpp
    src/gguf_reader.cpp
    src/dequantize.cpp
)
add_library(campello_weights::campello_weights ALIAS campello_weights)
target_compile_features(campello_weights PUBLIC cxx_std_20)
set_target_properties(campello_weights PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(campello_weights PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

# Only when built on its own: the other Campello libraries have an option of the
# same name, and theirs isn't meant for this one.
option(BUILD_TESTS "Build unit tests" OFF)
if(BUILD_TESTS AND PROJECT_IS_TOP_LEVEL)
    enable_testing()
    add_subdirectory(tests)
endif()
