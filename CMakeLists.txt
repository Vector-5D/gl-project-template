
cmake_minimum_required(VERSION 3.25)

project(gl-template-project
    VERSION 1.0.0
    DESCRIPTION "C++23 project"
    LANGUAGES C CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
find_package(OpenGL REQUIRED)
find_package(Freetype REQUIRED)

# GLFW
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

set_target_properties(glfw PROPERTIES
    SYSTEM TRUE
)

# GLM
add_subdirectory(external/glm)

set_target_properties(glm PROPERTIES
    SYSTEM TRUE
)

# GLAD
add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad SYSTEM PUBLIC
    external/glad/include
)

# Dear ImGui
set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/external/imgui")

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp

    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui SYSTEM PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)

# Executable
add_executable(${PROJECT_NAME}
    src/main.cpp
)

# Sources and libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    glad
    Freetype::Freetype
    imgui
)

# C++ standard
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/out"
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
)

# Disable warnings for third-party source files
if(MSVC)
  set(THIRD_PARTY_WARNINGS /W0)
else()
  set(THIRD_PARTY_WARNINGS -w)
endif()

foreach(target glfw glad imgui)
  target_compile_options(${target} PRIVATE
        ${THIRD_PARTY_WARNINGS}
    )
endforeach()

# Compiler warnings
if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE
        /W4
    )
else()
  target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Clang-Tidy
find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
  set_target_properties(${PROJECT_NAME} PROPERTIES
        CXX_CLANG_TIDY
            "${CLANG_TIDY_EXE};--config-file=${PROJECT_SOURCE_DIR}/.clang-tidy"
    )
endif()

# Copy compile_commands.json to project root
add_custom_target(copy_compile_commands ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PROJECT_BINARY_DIR}/compile_commands.json"
        "${PROJECT_SOURCE_DIR}/compile_commands.json"
    COMMENT "Copying compile_commands.json to project root"
)
