
#include "Defines.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "Camera.hpp"
#include "Texture.hpp"
#include "DirectionalLight.hpp"
#include "PointLight.hpp"
#include "SpotLight.hpp"
#include "Material.hpp"
#include "Model.hpp"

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

    constexpr GLint SCREEN_WIDTH_PX = 1366;
    constexpr GLint SCREEN_HEIGHT_PX = 768;

    constexpr float TO_RADIANS = (float)std::numbers::pi / 180.0f;

    constexpr const char* vertex_shader_path = "Shaders/vertex_shader.openglshader";
    constexpr const char* fragment_shader_path = "Shaders/fragment_shader.openglshader";

    constexpr const char* dsm_vertex_shader_path = "Shaders/dsm_vertex_shader.openglshader";
    constexpr const char* dsm_fragment_shader_path = "Shaders/dsm_fragment_shader.openglshader";

    constexpr const char* osm_vertex_shader_path = "Shaders/osm_vertex_shader.openglshader";
    constexpr const char* osm_geometry_shader_path = "Shaders/osm_geometry_shader.openglshader";
    constexpr const char* osm_fragment_shader_path = "Shaders/osm_fragment_shader.openglshader";

    std::vector<Mesh*> mesh_vec;
    std::vector<Shader*> shader_vec;

    Shader dsm_shader;
    Shader osm_shader;

    glm::mat4 projection;
    Camera camera;

    Texture brick_texture {"Textures/brick.png"};
    Texture dirt_texture {"Textures/dirt.png"};
    Texture plain_texture{ "Textures/plain.png" };

    Material shiny_material;
    Material dull_material;

    Model x_wing_model;
    Model blackhawk_model;

    DirectionalLight main_light;
    PointLight point_lights[MAX_POINT_LIGHT_COUNT];
    SpotLight spot_lights[MAX_SPOT_LIGHT_COUNT];

    GLint point_light_count = 0;
    GLint spot_light_count = 0;

    GLdouble delta_time = 0.0f;
    GLdouble last_time = 0.0f;

    GLfloat blackhawk_angle = 0.0f;

    GLuint uniform_projection_id = 0;
    GLuint uniform_model_id = 0;
    GLuint uniform_view_id = 0;
    GLuint uniform_eye_position_id = 0;

    GLuint uniform_specular_intensity = 0;
    GLuint uniform_shininess = 0;

    GLuint uniform_omni_light_position = 0;
    GLuint uniform_far_plane = 0;
}

void calculate_average_normals(
   unsigned int* indices,
   unsigned int num_indices,
   GLfloat* vertices,
   unsigned int num_vertices,
   unsigned int vertex_length,
   unsigned int normal_offset
)
{
   for (auto i = 0; i < num_indices; i += 3) // Handling x,y,z in one go, skip to next
   {
      unsigned int in0 = indices[i] * vertex_length;
      unsigned int in1 = indices[i+1] * vertex_length;
      unsigned int in2 = indices[i+2] * vertex_length;

      glm::vec3 v1{ 
         vertices[in1] - vertices[in0],
         vertices[in1 + 1] - vertices[in0 + 1],
         vertices[in1 + 2] - vertices[in0 + 2]
      };

      glm::vec3 v2{
         vertices[in2] - vertices[in0],
         vertices[in2 + 1] - vertices[in0 + 1],
         vertices[in2 + 2] - vertices[in0 + 2]
      };

      glm::vec3 normal = glm::cross(v1, v2);
      normal = glm::normalize(normal);

      // Reuse to edit normals
      in0 += normal_offset;
      in1 += normal_offset;
      in2 += normal_offset;

      vertices[in0] += normal.x;
      vertices[in0 + 1] += normal.y;
      vertices[in0 + 2] += normal.z;

      vertices[in1] += normal.x;
      vertices[in1 + 1] += normal.y;
      vertices[in1 + 2] += normal.z;

      vertices[in2] += normal.x;
      vertices[in2 + 1] += normal.y;
      vertices[in2 + 2] += normal.z;
   }

   for (auto j = 0; j < num_vertices / vertex_length; ++j)
   {
      unsigned int vertex_normal_offset = j * vertex_length + normal_offset;
      glm::vec3 vec(
         vertices[vertex_normal_offset],
         vertices[vertex_normal_offset + 1],
         vertices[vertex_normal_offset + 2]
      );
      vec = glm::normalize(vec);
      vertices[vertex_normal_offset] = vec.x;
      vertices[vertex_normal_offset + 1] = vec.y;
      vertices[vertex_normal_offset + 2] = vec.z;
   }
}

void create_mesh_objects()
{
    unsigned int indices[] = {
        0, 3, 1,
        1, 3, 2,
        2, 3, 0,
        0, 1, 2
    };

    unsigned int floor_indices[] = {
        0, 2, 1,
        1, 2, 3
    };

    // x, y, z, u, v, norm.x, norm.y, norm.z
    // normals start as zeros, calculate as average later (phong interpolation)
    GLfloat vertices[] = {
        -1.0f, -1.0f, -0.6f,    0.0f, 0.0f,   0.0f, 0.0f, 0.0f,
        0.0f, -1.0f, 1.0f,     0.5, 0.0f,    0.0f, 0.0f, 0.0f,
        1.0f, -1.0f, -0.6f,     1.0f, 0.0f,   0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,      0.5f, 1.0f,   0.0f, 0.0f, 0.0f
    };

    GLfloat floor_vertices[] = {
       -10.0f, 0.0f, -10.0f,   0.0f, 0.0f,                 0.0f, -1.0f, 0.0f,
       10.0f, 0.0f, -10.0f,    10.0f /* tiling */, 0.0f,   0.0f, -1.0f, 0.0f,
       -10.0f, 0.0f, 10.0f,    0.0f, 10.0f,                0.0f, -1.0f, 0.0f,
       10.0f, 0.0f, 10.0f,     10.0f, 10.0f,               0.0f, -1.0f, 0.0f
    };

    calculate_average_normals(indices, 12, vertices, 32, 8, 5);

    auto mesh_1 = new Mesh("FirstPyramid");
    mesh_1->create_mesh(vertices, indices, 32, 12);
    mesh_vec.push_back(mesh_1);

    auto mesh_2 = new Mesh("StupidPyramid");
    mesh_2->create_mesh(vertices, indices, 32, 12);
    mesh_vec.push_back(mesh_2);

    auto mesh_3 = new Mesh("FloorMesh");
    mesh_3->create_mesh(floor_vertices, floor_indices, 32, 6);
    mesh_vec.push_back(mesh_3);
}

bool create_shaders()
{
    bool return_value = true;

    auto shader_1 = new Shader();
    return_value &= shader_1->create_from_files(vertex_shader_path, fragment_shader_path);
    if (!return_value) 
       return false;
    shader_vec.push_back(shader_1);

    return_value &= dsm_shader.create_from_files(dsm_vertex_shader_path, dsm_fragment_shader_path);
    if (!return_value) 
       return false;

    return_value &= osm_shader.create_from_files(osm_vertex_shader_path, osm_geometry_shader_path, osm_fragment_shader_path);
    if (!return_value) 
       return false;

    return true;
}

void render_scene()
{
   glm::mat4 model{ 1.0f };
   model = glm::translate(model, glm::vec3{ 0.0f, 0.0f, -2.5f });
   //model = glm::scale(model, glm::vec3{ 0.4f, 0.4f, 1.0f });

   glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));

   brick_texture.use_texture();
   shiny_material.use_material(uniform_specular_intensity, uniform_shininess);

   mesh_vec[0]->render_mesh();

   ////////////////////////////////////////////////////////////////////

   model = glm::mat4{ 1.0f };
   model = glm::translate(model, glm::vec3{ 0.0f, 2.5f, -2.5f });

   glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));

   dirt_texture.use_texture();
   dull_material.use_material(uniform_specular_intensity, uniform_shininess);

   mesh_vec[1]->render_mesh();

   ////////////////////////////////////////////////////////////////////

   model = glm::mat4{ 1.0f };
   model = glm::translate(model, glm::vec3{ 0.0f, -2.0f, 0.0f });

   glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));

   dirt_texture.use_texture();
   shiny_material.use_material(uniform_specular_intensity, uniform_shininess);

   mesh_vec[2]->render_mesh();

   ////////////////////////////////////////////////////////////////////

   model = glm::mat4{ 1.0f };
   model = glm::translate(model, glm::vec3{ -12.0f, 0.0f, 18.0f });
   model = glm::scale(model, glm::vec3{ 0.01f, 0.01f, 0.01f });

   glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));

   shiny_material.use_material(uniform_specular_intensity, uniform_shininess);

   x_wing_model.render_model();

   ////////////////////////////////////////////////////////////////////
   blackhawk_angle += 0.1f;
   if (blackhawk_angle > 360.f)
      blackhawk_angle = 0.1f;

   model = glm::mat4{ 1.0f };
   model = glm::rotate(model, -blackhawk_angle * TO_RADIANS, glm::vec3(0.0f, 1.0f, 0.0f));
   model = glm::translate(model, glm::vec3{ -8.0f, 2.0f, 0.0f });
   model = glm::rotate(model, -20.0f * TO_RADIANS, glm::vec3(0.0f, 0.0f, 1.0f));
   model = glm::rotate(model, -90.0f * TO_RADIANS, glm::vec3(1.0f, 0, 0));
   model = glm::scale(model, glm::vec3{ 0.4f, 0.4f, 0.4f });

   glUniformMatrix4fv(uniform_model_id, 1, GL_FALSE, glm::value_ptr(model));

   shiny_material.use_material(uniform_specular_intensity, uniform_shininess);

   blackhawk_model.render_model();

   ////////////////////////////////////////////////////////////////////
}

void directional_shadow_map_pass(DirectionalLight* light)
{
   auto shader_context = dsm_shader.use_shader();

   glViewport(0, 0, light->get_shadow_map()->get_width(), light->get_shadow_map()->get_height());

   light->get_shadow_map()->write();
   glClear(GL_DEPTH_BUFFER_BIT);

   // Model already attached in each render pass
   uniform_model_id = dsm_shader.get_model_location();

   auto light_transform = light->calculate_light_transform();
   dsm_shader.set_directional_light_transform(&light_transform);

   render_scene();

   glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void omni_shadow_map_pass(PointLight* light)
{
   auto shader_context = osm_shader.use_shader();

   glViewport(0, 0, light->get_shadow_map()->get_width(), light->get_shadow_map()->get_height());

   light->get_shadow_map()->write();
   glClear(GL_DEPTH_BUFFER_BIT);

   // Model already attached in each render pass
   uniform_model_id = osm_shader.get_model_location();

   uniform_omni_light_position = osm_shader.get_omni_light_position_location();
   uniform_far_plane = osm_shader.get_far_plane_location();

   auto position = light->get_position();
   glUniform3f(uniform_omni_light_position, position.x, position.y, position.z);
   glUniform1f(uniform_far_plane, light->get_far_plane());
   osm_shader.set_light_matrices(light->calculate_light_transform());

   render_scene();

   glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void render_pass(glm::mat4 view_matrix)
{
   auto shader = shader_vec[0];
   auto shader_context = shader->use_shader();

   {
      uniform_model_id = shader->get_model_location();
      uniform_projection_id = shader->get_projection_location();
      uniform_view_id = shader->get_view_location();
      uniform_eye_position_id = shader->get_eye_position_location();

      uniform_specular_intensity = shader->get_specular_intensity_location();
      uniform_shininess = shader->get_shininess_location();

      glViewport(0, 0, SCREEN_WIDTH_PX, SCREEN_HEIGHT_PX);

      // Clear window
      glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT /* enable depth buffer */);

      glUniformMatrix4fv(uniform_projection_id, 1, GL_FALSE, glm::value_ptr(projection));
      glUniformMatrix4fv(uniform_view_id, 1, GL_FALSE, glm::value_ptr(view_matrix));
      glUniform3f(uniform_eye_position_id, camera.get_position().x, camera.get_position().y, camera.get_position().z);

      shader->set_directional_light(&main_light);
      auto light_transform = main_light.calculate_light_transform();
      shader->set_directional_light_transform(&light_transform);

      shader->set_point_lights(point_lights, point_light_count);
      shader->set_spot_lights(spot_lights, spot_light_count);

      // Texture 0 is for our textures used by models, use 1 instead
      main_light.get_shadow_map()->read(GL_TEXTURE1);
      shader->set_texture(0);
      shader->set_directional_shadow_map(1);

      // Lower position so flashlight effect is better
      glm::vec3 lower_light = camera.get_position();
      lower_light.y -= 0.3;
      //spot_lights[1].set_flash(lower_light, camera.get_direction());

      render_scene();
   }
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

    projection = glm::perspective(
       glm::radians(60.0f), /* FOV (y-direction) */
       (GLfloat)window.get_buffer_width() / (GLfloat)window.get_buffer_height(), /* aspect ratio */
       0.1f, /* start of projection (tip of cornea not inside head */
       100.0f /* end/limit of projection */
    );

    camera = Camera(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0.0f, 5.0f, 0.5f);

    auto result = brick_texture.load_texture_with_alpha();
    result &= dirt_texture.load_texture_with_alpha();
    result &= plain_texture.load_texture_with_alpha();
    assert(result);

    shiny_material = Material(4.0f, 156.0f);
    dull_material = Material(0.3f, 4.0f);

    x_wing_model.load_model("Models/x-wing.obj");
    blackhawk_model.load_model("Models/uh60.obj");

    main_light = DirectionalLight(
       2048, 2048 /* shadow dimms */,
       1.0f, 1.0f, 1.0f /* color*/,
       0.1f, 0.3f /* intensities */,
       0.0f, -15.0f, -10.0f /* direction */
    );

    point_lights[0] = PointLight(
       1024, 1024 /* shadow dimms */,
       0.01f, 100.0f /* near, far */,
       0.0f, 0.0f, 1.0f /* color*/, 
       0.0f, 0.1f /* intensities */, 
       0.0f, 0.0f, 0.0f /* position */,
       0.3f, 0.2f, 0.1f /* scales */
    );
    ++point_light_count;

    point_lights[1] = PointLight(
       1024, 1024 /* shadow dimms */,
       0.01f, 100.0f /* near, far */,
       0.0f, 1.0f, 0.0f /* color*/, 
       0.0f, 0.1f /* intensities */, 
       -4.0f, 2.0f, 0.0f /* position */, 
       0.3f, 0.1f, 0.1f /* scales */
    );
    ++point_light_count;

    spot_lights[0] = SpotLight(
       1024, 1024 /* shadow dimms */,
       0.01f, 100.0f /* near, far */,
       1.0f, 1.0f, 1.0f /* color */, 
       0.0f, 1.0f /* intensities */,
       0.0f, 0.0f, 0.0f /* position */, 
       0.0f, -1.0f, 0.0f /* direction */, 
       1.0f, 0.0f, 0.0f /* scales */, 
       20.0f /* edge */
    );
    ++spot_light_count;

    spot_lights[1] = SpotLight(
       1024, 1024 /* shadow dimms */,
       0.01f, 100.0f /* near, far */,
       1.0f, 1.0f, 1.0f /* color */,
       0.0f, 2.0f /* intensities */,
       0.0f, -1.5f, 0.0f /* position */,
       -100.0f, -1.0f, 0.0f /* direction */,
       1.0f, 0.0f, 0.0f /* scales */,
       20.0f /* edge */
    );
    ++spot_light_count;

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

        directional_shadow_map_pass(&main_light);

        for (auto i = 0; i < point_light_count; ++i)
        {
           omni_shadow_map_pass(&point_lights[i]);
        }

        for (auto i = 0; i < spot_light_count; ++i)
        {
           omni_shadow_map_pass(&spot_lights[i]);
        }

        render_pass(camera.calculate_view_matrix());

        window.swap_buffers();
    }

    return terminate_app("Program complete!", true);
}

