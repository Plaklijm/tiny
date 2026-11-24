file(GLOB_RECURSE APP_FILES CONFIGURE_DEPENDS
        {CMAKE_CURRENT_SOURCE_DIR}/include/*.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
list(FILTER APP_FILES EXCLUDE REGEX "/main\\.cpp$")

add_library(app_lib OBJECT ${APP_FILES})

target_include_directories(app_lib PUBLIC include)
target_link_libraries(app_lib PUBLIC
        math
        raylib
        rlimgui
        raygizmo
)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE app_lib)

add_custom_target(app_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:app>/resources
        COMMENT "Copying app resources")
add_dependencies(app app_resources)
