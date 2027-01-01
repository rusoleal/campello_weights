include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(campello_weights_tests
    test_json.cpp
    test_safetensors_reader.cpp
    test_gguf_reader.cpp
    test_dequantize.cpp
)
target_compile_definitions(campello_weights_tests PRIVATE
    CAMPELLO_WEIGHTS_TEST_FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
target_link_libraries(campello_weights_tests campello_weights GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(campello_weights_tests DISCOVERY_TIMEOUT 60)
