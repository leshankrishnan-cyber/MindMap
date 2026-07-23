cmake_minimum_required(VERSION 3.24)

project(MindMap LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ---------------------------
# Raylib
# ---------------------------
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

# ---------------------------
# Raygui (header-only)
# ---------------------------
FetchContent_Declare(
    raygui
    GIT_REPOSITORY https://github.com/raysan5/raygui.git
    GIT_TAG 4.0
    GIT_SHALLOW TRUE
)

FetchContent_GetProperties(raygui)
if(NOT raygui_POPULATED)
    FetchContent_Populate(raygui)
endif()

# ---------------------------
# Project sources
# ---------------------------
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(MindMap ${SOURCES} app.rc)

# ---------------------------
# Include directories
# ---------------------------
target_include_directories(MindMap PRIVATE
    headerfiles
    ${raygui_SOURCE_DIR}/src
)

# ---------------------------
# Link libraries
# ---------------------------
target_link_libraries(MindMap PRIVATE raylib)

if (WIN32)
    target_link_options(MindMap PRIVATE
        "/SUBSYSTEM:WINDOWS"
        "/ENTRY:mainCRTStartup"
    )
endif()

# ---------------------------
# Copy shaders after build
# ---------------------------
add_custom_command(TARGET MindMap POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:MindMap>/shaders
)

add_custom_command(TARGET MindMap POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:MindMap>/resources
)