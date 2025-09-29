cmake_minimum_required(VERSION 3.10)
project(MOBA_Client)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/graphics
    ${CMAKE_SOURCE_DIR}/include/ui
    ${CMAKE_SOURCE_DIR}/external/glfw/include
)

# Client source files
set(CLIENT_SOURCES
    src/main.cpp
    src/graphics/renderer_2d.c
    src/graphics/texture.c
    src/graphics/font.c
    src/ui/ui_element.c
    src/ui/ui_manager.c
    src/ui/button.c
    src/ui/joystick.c
    src/ui/healthbar.c
    src/ui/skillbar.c
    src/ui/minimap.c
    src/ui/tooltip.c
    src/ui/particle.c
    src/ui/theme.c
    src/ui/timer.c
    src/ui/sound.c
    src/ui/anim.c
    src/ui/chatbox.c
    src/ui/scoreboard.c
    src/ui/notification.c
)

# Create client executable
add_executable(moba_client ${CLIENT_SOURCES})

# Link libraries
target_link_libraries(moba_client 
    glfw 
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)

# Copy assets to build directory
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})

# Platform-specific settings
if(WIN32)
    # Copy GLFW DLL to build directory
    file(COPY ${CMAKE_SOURCE_DIR}/glfw3.dll DESTINATION ${CMAKE_BINARY_DIR})
endif()

# Set output directory
set_target_properties(moba_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
