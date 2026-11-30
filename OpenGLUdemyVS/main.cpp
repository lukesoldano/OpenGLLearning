
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "Camera.hpp"
#include "Texture.hpp"

#include <GL/glew.h>

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <assert.h>
#include <cmath>
#include <iostream>
#include <numbers>
#include <string.h>
#include <vector>

// Note from slides, use this for identity matrix: glm::mat4 model(1.0f);
namespace
{
    constexpr int PROGRAM_EXIT_SUCCESS = 0;
    constexpr int PROGRAM_EXIT_ERR = 1;

    constexpr const char* WINDOW_NAME = "My Window!";

    constexpr GLint SCREEN_WIDTH_PX = 800;
    constexpr GLint SCREEN_HEIGHT_PX = 600;

    constexpr float TO_RADIANS = (float)std::numbers::pi / 180.0f;

    constexpr const char* vertex_shader_path = "Shaders/vertex_shader.openglshader";
    constexpr const char* fragment_shader_path = "Shaders/fragment_shader.openglshader";

    std::vector<Mesh*> mesh_vec;
    std::vector<Shader*> shader_vec;

    Camera camera;

    Texture brick_texture {"Textures/brick.png"};
    Texture dirt_texture {"Textures/dirt.png"};

    GLdouble delta_time = 0.0f;
    GLdouble last_time = 0.0f;
}

void create_mesh_objects()
{
    unsigned int indices[] = {
        0, 3, 1,
        1, 3, 2,
        2, 3, 0,
        0, 1, 2
    };

    // x, y, z, u, v
    GLfloat vertices[] = {
        -1.0f, -1.0f, 0.0f,    0.0f, 0.0f,
        0.0f, -1.0f, 1.0f,     0.5, 0.0f,
        1.0f, -1.0f, 0.0f,     1.0f, 0.0f,
        0.0f, 1.0f, 0.0f,      0.5f, 1.0f
    };

    auto mesh_1 = new Mesh("FirstPyramid");
    mesh_1->create_mesh(vertices, indices, 5*4, 12);
    mesh_vec.push_back(mesh_1);

    auto mesh_2 = new Mesh("StupidPyramid");
    mesh_2->create_mesh(vertices, indices, 5*4, 12);
    mesh_vec.push_back(mesh_2);
}

bool create_shaders()
{
    bool return_value = true;

    auto shader_1 = new Shader();
    return_value &= shader_1->create_from_files(vertex_shader_path, fragment_shader_path);
    if (!return_value) return false;
    shader_vec.push_back(shader_1);

    return true;
}

int terminate_app(const char* print_str, bool success)
{
    std::cout << print_str << std::endl;

    for (const auto* mesh : mesh_vec)
    {
        delete mesh;
    }
    mesh_vec.clear();

    for (const auto* shader : shader_vec)
    {
        delete shader;
    }
    shader_vec.clear();

    return success ? PROGRAM_EXIT_SUCCESS : PROGRAM_EXIT_ERR;
}

int main(int argc, void** argv)
{
    std::cout << "Program started..." << std::endl;

    Window window(WINDOW_NAME, SCREEN_WIDTH_PX, SCREEN_HEIGHT_PX);
    if (window.initialize() != 0)
    {
        window.~Window();
        return terminate_app("Failed to initialize window!", false);
    }

    create_mesh_objects();

    if (!create_shaders())
        return terminate_app("Failed to create shaders!", false);

    camera = Camera(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0.0f, 5.0f, 0.5f);

    GLuint uniform_projection_id = 0;
    GLuint uniform_model_id = 0;
    GLuint uniform_view_id = 0;

    glm::mat4 projection = glm::perspective(
        45.0f, /* FOV (y-direction) */ 
        (GLfloat)window.get_buffer_width() / (GLfloat)window.get_buffer_height(), /* aspect ratio */
        0.1f, /* start of projection (tip of cornea not inside head */
        100.0f /* end/limit of projection */
    );

    auto result = brick_texture.load_texture();
    result &= dirt_texture.load_texture();
    assert(result);

    // Main loop
    while (!window.should_close())
    {
        GLdouble current_time = glfwGetTime(); // SDL_GetPerformanceCounter(); (Gets ticks or something/not seconds)
        delta_time = current_time - last_time; // Divide by SDL_GetPerformanceFrequency();
        last_time = current_time;

        // Get an handle user event
        glfwPollEvents();

        camera.key_control(window.get_keys(), static_cast<GLfloat>(delta_time));
        camera.mouse_control(
            static_cast<GLfloat>(window.get_cursor_x_change()), 
            static_cast<GLfloat>(window.get_cursor_y_change())
        );

        // Clear window
        glClearColor(0.5f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT /* enable depth buffer */);

        {
            auto shader = shader_vec[0];
            auto shader_context = shader->use_shader();
            uniform_model_id = shader->get_model_location();
            uniform_projection_id = shader->get_projection_location();
            uniform_view_id = shader->get_view_location();

            {
                glm::mat4 model{ 1.0f };
                model = glm::translate(model, glm::vec3{0.0f, 0.0f, -2.5f});
                model = glm::scale(model, glm::vec3{ 0.4f, 0.4f, 1.0f });

                glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));
                glUniformMatrix4fv(uniform_projection_id, 1, GL_FALSE, glm::value_ptr(projection));
                glUniformMatrix4fv(uniform_view_id, 1, GL_FALSE, glm::value_ptr(camera.calculate_view_matrix()));

                brick_texture.use_texture();

                mesh_vec[0]->render_mesh();

                model = glm::mat4{ 1.0f };
                model = glm::translate(model, glm::vec3{ 0.0f, 1.0f, -2.5f });
                model = glm::scale(model, glm::vec3{ 0.4f, 0.4f, 1.0f });

                glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));
                // projection not needed to repeat

                dirt_texture.use_texture();

                mesh_vec[1]->render_mesh();
            }
        }

        window.swap_buffers();
    }

    return terminate_app("Program complete!", true);
}

