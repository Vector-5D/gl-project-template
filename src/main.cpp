// SPDX-License-Identifier: MIT
// main.cpp - OpenGL project template entrypoint.

// Generated GLAD, GLFW and FreeType wrappers ------------------------------------------------------
#include "wrap/gl/gl-constants.h"
#include "wrap/gl/gl-functions.h"
#include <wrap/ft/ft.h>
#include <wrap/gl/gl.h>
#include <wrap/glfw/glfw.h>

// Other third-party libraries ---------------------------------------------------------------------
#include <glm/glm.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

// Language shortcuts / extensions -----------------------------------------------------------------
#include <lang/attributes.h>

// Standard library --------------------------------------------------------------------------------
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// Loads a shader source file using the given path and returns the contents. -----------------------
std::string load_shader_source(const char* path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        std::cerr << "Failed to open shader: " << path << '\n';
        return {};
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Processes user input during the main loop. ------------------------------------------------------
void process_input(glfw::window* window) {
    if (glfw::get_key(window, glfw::key::escape) == glfw::action::press) {
        glfw::set_window_should_close(window, true);
    }
}

// Callback function to be ran on window resizes. --------------------------------------------------
void framebuffer_size_callback(MU glfw::window* window, int width, int height) {
    gl::viewport(0, 0, width, height);
}

// Compiles a shader using a given type and source string. -----------------------------------------
gl::uint_t compile_shader(gl::enum_t type, const std::string& source) {
    gl::uint_t shader = gl::create_shader(type);

    const gl::char_t* source_ptr = source.c_str();
    gl::shader_source(shader, 1, &source_ptr, nullptr);
    gl::compile_shader(shader);

    gl::int_t success;
    gl::char_t info_log[512];

    gl::get_shader_iv(shader, gl::k_compile_status, &success);

    if (!success) {
        gl::get_shader_info_log(shader, 512, nullptr, info_log);
        std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << info_log << '\n';
        gl::delete_shader(shader);
        return 0;
    }

    return shader;
}

// Creates a shader program using a vertex shader and a fragment shader. ---------------------------
gl::uint_t create_shader_program(gl::uint_t vertex_shader, gl::uint_t fragment_shader) {
    gl::uint_t program = gl::create_program();

    gl::attach_shader(program, vertex_shader);
    gl::attach_shader(program, fragment_shader);
    gl::link_program(program);

    gl::int_t success;
    gl::char_t info_log[512];

    gl::get_program_iv(program, gl::k_link_status, &success);

    if (!success) {
        gl::get_program_info_log(program, 512, nullptr, info_log);
        std::cerr << "ERROR::PROGRAM::LINK::FAILED\n" << info_log << '\n';
        gl::delete_program(program);
        return 0;
    }

    return program;
}

// Program entry point. ----------------------------------------------------------------------------
int main() {
    // =============================================================================================
    // INITIALIZATION
    // =============================================================================================

    // Initialize GLFW. ----------------------------------------------------------------------------
    if (!glfw::init()) {
        std::cerr << "Failed to initialize GLFW.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // Set GLFW window hints. ----------------------------------------------------------------------
    glfw::window_hint(glfw::k_context_version_major, 3);
    glfw::window_hint(glfw::k_context_version_minor, 3);
    glfw::window_hint(glfw::k_opengl_profile, glfw::k_opengl_core_profile);

    // Create a GLFW window. -----------------------------------------------------------------------
    glfw::window* window =
        glfw::create_window(800, 600, "OpenGL Project Template", nullptr, nullptr);

    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    glfw::make_context_current(window); // Make it the current window.

    // Load GLAD. ----------------------------------------------------------------------------------
    if (!gl::load(glfw::get_proc_address)) {
        std::cerr << "Failed to load GLAD.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // Initialize Dear ImGui. ----------------------------------------------------------------------
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");

    // Set the window resize callback function. ----------------------------------------------------
    glfw::set_framebuffer_size_callback(window, framebuffer_size_callback);
    int fb_width, fb_height;
    glfw::get_framebuffer_size(window, &fb_width, &fb_height);
    gl::viewport(0, 0, fb_width, fb_height);

    // =============================================================================================
    // RENDERING DATA SETUP
    // =============================================================================================

    // Vertex data and indices definition. ---------------------------------------------------------
    // clang-format off
    gl::float_t vertices[] = {
        -0.5f, -0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f,
         0.5f,  0.5f, 0.0f,
         0.5f, -0.5f, 0.0f
    };

    gl::uint_t indices[] = {
        0, 1, 2,
        0, 2, 3
    };
    // clang-format on

    // Generating vertex arrays and object buffers. ------------------------------------------------
    gl::uint_t vao, vbo, ebo;
    gl::gen_vertex_arrays(1, &vao);
    gl::gen_buffers(1, &vbo);
    gl::gen_buffers(1, &ebo);

    // Bind vertex array object to store rendering configuration.  ---------------------------------
    gl::bind_vertex_array(vao);

    // Bind vertex buffer object and set vertex data. ----------------------------------------------
    gl::bind_buffer(gl::k_array_buffer, vbo);
    gl::buffer_data(gl::k_array_buffer, sizeof(vertices), vertices, gl::k_static_draw);

    // Bind element buffer object and set indices data. --------------------------------------------
    gl::bind_buffer(gl::k_element_array_buffer, ebo);
    gl::buffer_data(gl::k_element_array_buffer, sizeof(indices), indices, gl::k_static_draw);

    // Set vertex attribute pointers for vertex data. ----------------------------------------------
    gl::vertex_attrib_pointer(0, 3, gl::k_float, gl::k_false, 3 * sizeof(gl::float_t), nullptr);
    gl::enable_vertex_attrib_array(0);

    // =============================================================================================
    // SHADERS
    // =============================================================================================

    // Load source files for shaders. --------------------------------------------------------------
    std::string vertex_source = load_shader_source("shaders/basic.vert");
    std::string red_fragment_source = load_shader_source("shaders/red.frag");
    std::string blue_fragment_source = load_shader_source("shaders/blue.frag");

    if (vertex_source.empty() || red_fragment_source.empty() || blue_fragment_source.empty()) {
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // Compile shaders. ----------------------------------------------------------------------------
    gl::uint_t vertex_shader = compile_shader(gl::k_vertex_shader, vertex_source);
    gl::uint_t red_fragment_shader = compile_shader(gl::k_fragment_shader, red_fragment_source);
    gl::uint_t blue_fragment_shader = compile_shader(gl::k_fragment_shader, blue_fragment_source);

    if (!vertex_shader || !red_fragment_shader || !blue_fragment_shader) {
        gl::delete_shader(vertex_shader);
        gl::delete_shader(red_fragment_shader);
        gl::delete_shader(blue_fragment_shader);
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // Create shader programs. ---------------------------------------------------------------------
    gl::uint_t red_shader_program = create_shader_program(vertex_shader, red_fragment_shader);
    gl::uint_t blue_shader_program = create_shader_program(vertex_shader, blue_fragment_shader);

    gl::delete_shader(vertex_shader);
    gl::delete_shader(red_fragment_shader);
    gl::delete_shader(blue_fragment_shader);

    if (!red_shader_program || !blue_shader_program) {
        gl::delete_program(red_shader_program);
        gl::delete_program(blue_shader_program);
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // =============================================================================================
    // APPLICATION STATE
    // =============================================================================================

    static bool wireframe = false;
    static float clear_color[3] = {0.1f, 0.1f, 0.1f};

    // =============================================================================================
    // MAIN LOOP
    // =============================================================================================

    while (!glfw::window_should_close(window)) {
        // Process user input. ---------------------------------------------------------------------
        process_input(window);

        // Update state. ---------------------------------------------------------------------------
        if (wireframe) {
            gl::polygon_mode(gl::k_front_and_back, gl::k_line);
        } else {
            gl::polygon_mode(gl::k_front_and_back, gl::k_fill);
        }

        // Rendering. ------------------------------------------------------------------------------
        gl::clear_color(clear_color[0], clear_color[1], clear_color[2], 1.0f);
        gl::clear(gl::k_color_buffer_bit);

        gl::bind_vertex_array(vao);

        gl::use_program(red_shader_program);
        gl::draw_elements(gl::k_triangles, 3, gl::k_unsigned_int, nullptr);

        gl::use_program(blue_shader_program);
        gl::draw_elements(gl::k_triangles, 3, gl::k_unsigned_int, (void*)(3 * sizeof(gl::uint_t)));

        // Dear ImGUI rendering initialization.  ---------------------------------------------------
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Create Dear ImGUI interface. ------------------------------------------------------------
        ImGui::Begin("Debug");

        ImGui::Text("Hello, Dear ImGui!");
        ImGui::ColorEdit3("Background color", clear_color);
        ImGui::Checkbox("Wireframe", &wireframe);
        if (ImGui::Button("Reset")) {
            clear_color[0] = 0.1f;
            clear_color[1] = 0.1f;
            clear_color[2] = 0.1f;
        }

        ImGui::End();

        // Render Dear ImGUI interface. ------------------------------------------------------------
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Swap buffers and poll events. -----------------------------------------------------------
        glfw::swap_buffers(window);
        glfw::poll_events();
    }

    // =============================================================================================
    // CLEANUP
    // =============================================================================================

    gl::delete_vertex_arrays(1, &vao);
    gl::delete_buffers(1, &vbo);
    gl::delete_buffers(1, &ebo);

    gl::delete_program(red_shader_program);
    gl::delete_program(blue_shader_program);

    glfw::terminate();

    return EXIT_SUCCESS;
}
