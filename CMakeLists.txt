cmake_minimum_required(VERSION 3.20)
project(NetworkPong VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#  vcpkg toolchain (set via cmake preset or command line) 
# Pass: -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
# OR use the CMakePresets.json provided.

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

#  Sources 
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Ball.cpp
    src/Paddle.cpp
    src/Network.cpp
    src/Renderer.cpp
)

add_executable(NetworkPong ${SOURCES})

target_include_directories(NetworkPong PRIVATE include)

target_link_libraries(NetworkPong PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ws2_32          # Winsock2 – built into Windows SDK
)

# Copy SFML DLLs next to the exe on Windows
if(WIN32)
    add_custom_command(TARGET NetworkPong POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:NetworkPong>
            $<TARGET_FILE_DIR:NetworkPong>
        COMMAND_EXPAND_LISTS
    )
endif()

# Copy server.cfg next to the exe after every build
add_custom_command(TARGET NetworkPong POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/server.cfg
        $<TARGET_FILE_DIR:NetworkPong>/server.cfg
)
