cmake_minimum_required(VERSION 3.26)
project(tiny LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FETCHCONTENT_BASE_DIR ${CMAKE_SOURCE_DIR}/.deps/${CMAKE_BUILD_TYPE} CACHE PATH "")

include(cmake/Dependencies.cmake)
enable_testing()

if(WIN32 AND NOT MSVC)
    add_link_options(-static)
endif()

add_subdirectory(app)
add_subdirectory(math)
add_subdirectory(tests)
