
// Generated GLAD and GLFW wrappers
#include <wrap/gl/gl.h>
#include <wrap/glfw/glfw.h>

// GLM
#include <glm/glm.hpp>

// Language shortcuts / extensions
#include <lang/attributes.h>

// Standard library
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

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

void process_input(glfw::window* window) {
    if (glfw::get_key(window, glfw::key::escape) == glfw::action::press) {
        glfw::set_window_should_close(window, true);
    }
}

void framebuffer_size_callback(MU glfw::window* window, int width, int height) {
    gl::viewport(0, 0, width, height);
}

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

int main() {
    if (!glfw::init()) {
        std::cerr << "Failed to initialize GLFW.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    glfw::window_hint(glfw::k_context_version_major, 3);
    glfw::window_hint(glfw::k_context_version_minor, 3);
    glfw::window_hint(glfw::k_opengl_profile, glfw::k_opengl_core_profile);

    glfw::window* window = glfw::create_window(800, 600, "Learn OpenGL", nullptr, nullptr);

    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    glfw::make_context_current(window);

    if (!gl::load(glfw::get_proc_address)) {
        std::cerr << "Failed to load GLAD.\n";
        glfw::terminate();
        return EXIT_FAILURE;
    }

    glfw::set_framebuffer_size_callback(window, framebuffer_size_callback);

    int fb_width, fb_height;
    glfw::get_framebuffer_size(window, &fb_width, &fb_height);
    gl::viewport(0, 0, fb_width, fb_height);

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

    gl::uint_t vao, vbo, ebo;

    gl::gen_vertex_arrays(1, &vao);
    gl::gen_buffers(1, &vbo);
    gl::gen_buffers(1, &ebo);

    gl::bind_vertex_array(vao);

    gl::bind_buffer(gl::k_array_buffer, vbo);
    gl::buffer_data(gl::k_array_buffer, sizeof(vertices), vertices, gl::k_static_draw);

    gl::bind_buffer(gl::k_element_array_buffer, ebo);
    gl::buffer_data(gl::k_element_array_buffer, sizeof(indices), indices, gl::k_static_draw);

    gl::vertex_attrib_pointer(0, 3, gl::k_float, gl::k_false, 3 * sizeof(gl::float_t), nullptr);
    gl::enable_vertex_attrib_array(0);

    // LOAD SHADERS
    std::string vertex_source = load_shader_source("shaders/basic.vert");
    std::string red_fragment_source = load_shader_source("shaders/red.frag");
    std::string blue_fragment_source = load_shader_source("shaders/blue.frag");

    if (vertex_source.empty() || red_fragment_source.empty() || blue_fragment_source.empty()) {
        glfw::terminate();
        return EXIT_FAILURE;
    }

    // COMPILE SHADERS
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

    // CREATE SHADER PROGRAMS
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

    gl::polygon_mode(gl::k_front_and_back, gl::k_line);

    // RENDER LOOP
    while (!glfw::window_should_close(window)) {
        process_input(window);

        gl::clear_color(1.0f, 1.0f, 1.0f, 1.0f);
        gl::clear(gl::k_color_buffer_bit);

        gl::bind_vertex_array(vao);

        gl::use_program(red_shader_program);
        gl::draw_elements(gl::k_triangles, 3, gl::k_unsigned_int, nullptr);

        gl::use_program(blue_shader_program);
        gl::draw_elements(gl::k_triangles, 3, gl::k_unsigned_int, (void*)(3 * sizeof(gl::uint_t)));

        glfw::swap_buffers(window);
        glfw::poll_events();
    }

    // CLEANUP
    gl::delete_vertex_arrays(1, &vao);
    gl::delete_buffers(1, &vbo);
    gl::delete_buffers(1, &ebo);

    gl::delete_program(red_shader_program);
    gl::delete_program(blue_shader_program);

    glfw::terminate();

    return EXIT_SUCCESS;
}
