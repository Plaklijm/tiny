file(GLOB_RECURSE MATH_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp)

add_library(math INTERFACE) # set math as an interface library, meaning its header only, nothing gets compiled, just included
target_sources(math INTERFACE
        FILE_SET HEADERS
        BASE_DIRS include
        FILES ${MATH_HEADERS})

# enforce C++20 compiling by everything that includes this lib
target_compile_features(math INTERFACE cxx_std_20)

foreach(header ${MATH_HEADERS})
    get_filename_component(name ${header} NAME_WE)
    set(check_src ${CMAKE_CURRENT_BINARY_DIR}/header_check/${name}.cpp)
    file(CONFIGURE OUTPUT ${check_src} CONTENT "#include \"${header}\"\n")
    list(APPEND HEADER_CHECK_SOURCES ${check_src})
endforeach()

# OBJECT library: compiles the check files but never links them
add_library(math_header_check OBJECT ${HEADER_CHECK_SOURCES})
target_link_libraries(math_header_check PRIVATE math)