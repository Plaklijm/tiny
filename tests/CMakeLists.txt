file(GLOB_RECURSE TEST_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
add_executable(tests ${TEST_FILES})

target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/utils)

target_link_libraries(tests PRIVATE math glm::glm Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(tests)
