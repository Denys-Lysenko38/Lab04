cmake_minimum_required(VERSION 3.20)
project(SFML_Collision LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg_installed/x64-windows/share/sfml/SFMLConfig.cmake")
    list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg_installed/x64-windows")
endif()

find_package(SFML COMPONENTS Graphics Window System CONFIG REQUIRED)
# Copy resources into the build tree for launch configurations using the build directory as working directory
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/resources" DESTINATION "${CMAKE_BINARY_DIR}")
add_executable(SFML_Collision main.cpp)
target_link_libraries(SFML_Collision PRIVATE SFML::Graphics SFML::Window SFML::System)

add_custom_command(TARGET SFML_Collision POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:SFML_Collision>/resources"
    VERBATIM
)

