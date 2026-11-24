file(GLOB_RECURSE MATH_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp)

add_library(math INTERFACE) # set math as an interface library, meaning its header only, nothing gets compiled, just included
target_sources(math INTERFACE
        FILE_SET HEADERS
        BASE_DIRS include
        FILES ${MATH_HEADERS})