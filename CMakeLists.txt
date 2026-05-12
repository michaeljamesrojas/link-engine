cmake_minimum_required(VERSION 3.20)
project(LinkEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Engine sources ---
set(ENGINE_SOURCES
    engine/app/Application.cpp
    engine/app/Editor.cpp
    engine/app/Project.cpp
    engine/ecs/ComponentRegistry.cpp
    engine/ecs/SceneManager.cpp
    engine/ecs/Serializer.cpp
    engine/platform/Audio.cpp
    engine/platform/Input.cpp
    engine/platform/Window.cpp
    engine/reflection/Reflection.cpp
    engine/rendering/Renderer.cpp
    engine/shared/Time.cpp
)

# --- Dear ImGui sources ---
set(IMGUI_SOURCES
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_demo.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_sdl2.cpp
    third_party/imgui/backends/imgui_impl_sdlrenderer2.cpp
)

# --- tinyfiledialogs ---
set(TINYFD_SOURCES
    third_party/tinyfiledialogs/tinyfiledialogs.c
)

# --- Executable ---
add_executable(LinkEngine
    main.cpp
    ${ENGINE_SOURCES}
    ${IMGUI_SOURCES}
    ${TINYFD_SOURCES}
)

# --- Include directories ---
# Project root so "engine/app/Application.h" resolves from main.cpp
target_include_directories(LinkEngine PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/third_party/imgui
    ${CMAKE_SOURCE_DIR}/third_party/imgui/backends
    ${CMAKE_SOURCE_DIR}/third_party/nlohmann
    ${CMAKE_SOURCE_DIR}/third_party/tinyfiledialogs
)

# --- Find and link SDL2 libraries ---
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)
pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)

target_include_directories(LinkEngine PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
    ${SDL2_MIXER_INCLUDE_DIRS}
)

target_link_libraries(LinkEngine PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    ${SDL2_MIXER_LIBRARIES}
)

target_link_directories(LinkEngine PRIVATE
    ${SDL2_LIBRARY_DIRS}
    ${SDL2_TTF_LIBRARY_DIRS}
    ${SDL2_MIXER_LIBRARY_DIRS}
)

# --- Copy assets directory next to the binary ---
add_custom_command(TARGET LinkEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:LinkEngine>/assets
    COMMENT "Copying assets to build directory"
)
