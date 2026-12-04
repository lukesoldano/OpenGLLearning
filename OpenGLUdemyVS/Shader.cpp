#include "Shader.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>

namespace
{
    std::string read_file(const char* path)
    {
        std::string file_contents = "";
        std::ifstream file_stream(path, std::ios::in);

        if (!file_stream.is_open())
        {
            std::cout << "Failed to read file, file does not exist! " << path << std::endl;
            return file_contents;
        }

        std::string line = "";
        while (!file_stream.eof())
        {
            std::getline(file_stream, line);
            file_contents.append(line + "\n");
        }

        return file_contents;
    }
}

Shader::~Shader()
{
    clear_shader();
}

ShaderContext Shader::use_shader()
{
    glUseProgram(m_shader_id);
    return ShaderContext{};
}

void Shader::clear_shader()
{
    if (m_shader_id != 0)
    {
        glDeleteProgram(m_shader_id);
    }

    m_uniform_projection_id = 0;
    m_uniform_model_id = 0;
    m_uniform_view_id = 0;
}

void Shader::set_directional_light(DirectionalLight* light)
{
   light->use_light(
      m_uniform_directional_light.m_uniform_ambient_intensity_id,
      m_uniform_directional_light.m_uniform_color_id,
      m_uniform_directional_light.m_uniform_diffuse_intensity_id,
      m_uniform_directional_light.m_uniform_direction_id
   );
}


void Shader::set_point_lights(PointLight* lights, GLint light_count)
{
   if (light_count > MAX_POINT_LIGHT_COUNT)
      light_count = MAX_POINT_LIGHT_COUNT;

   glUniform1i(m_uniform_point_light_count_id, light_count);

   for (auto i = 0; i < light_count; ++i)
   {
      lights[i].use_light(
         m_uniform_point_lights[i].m_uniform_ambient_intensity_id,
         m_uniform_point_lights[i].m_uniform_color_id,
         m_uniform_point_lights[i].m_uniform_diffuse_intensity_id,
         m_uniform_point_lights[i].m_uniform_position_id,
         m_uniform_point_lights[i].m_uniform_constant_id,
         m_uniform_point_lights[i].m_uniform_linear_id,
         m_uniform_point_lights[i].m_uniform_exponent_id
      );
   }
}

void Shader::set_spot_lights(SpotLight* lights, GLint light_count)
{
   if (light_count > MAX_SPOT_LIGHT_COUNT)
      light_count = MAX_SPOT_LIGHT_COUNT;

   glUniform1i(m_uniform_spot_light_count_id, light_count);

   for (auto i = 0; i < light_count; ++i)
   {
      lights[i].use_light(
         m_uniform_spot_lights[i].m_uniform_ambient_intensity_id,
         m_uniform_spot_lights[i].m_uniform_color_id,
         m_uniform_spot_lights[i].m_uniform_diffuse_intensity_id,
         m_uniform_spot_lights[i].m_uniform_position_id,
         m_uniform_spot_lights[i].m_uniform_direction_id,
         m_uniform_spot_lights[i].m_uniform_constant_id,
         m_uniform_spot_lights[i].m_uniform_linear_id,
         m_uniform_spot_lights[i].m_uniform_exponent_id,
         m_uniform_spot_lights[i].m_uniform_edge_id
      );
   }
}

void Shader::set_texture(GLuint texture_unit)
{
   glUniform1i(m_uniform_texture_id, texture_unit);
}

void Shader::set_directional_shadow_map(GLuint texture_unit)
{
   glUniform1i(m_uniform_directional_shadow_map_id, texture_unit);
}

void Shader::set_directional_light_transform(glm::mat4* transform)
{
   glUniformMatrix4fv(m_uniform_directional_light_transform_id, 1, GL_FALSE, glm::value_ptr(*transform));
}

void Shader::set_light_matrices(std::vector<glm::mat4>&& matrices)
{
   // size should be 6
   for (auto i = 0; i < matrices.size(); ++i)
   {
      glUniformMatrix4fv(m_uniform_light_matrices_id[i], 1, GL_FALSE, glm::value_ptr(matrices[i]));
   }
}

bool Shader::create_from_files(const char* vertex_shader_path, const char* fragment_shader_path)
{
    std::string vertex_shader = read_file(vertex_shader_path);
    std::string fragment_shader = read_file(fragment_shader_path);

    if (vertex_shader.empty() || fragment_shader.empty())
        return false;

    return create_from_string(vertex_shader.c_str(), fragment_shader.c_str());

}

bool Shader::create_from_files(const char* vertex_shader_path, const char* geometry_shader_path, const char* fragment_shader_path)
{
   std::string vertex_shader = read_file(vertex_shader_path);
   std::string geometry_shader = read_file(geometry_shader_path);
   std::string fragment_shader = read_file(fragment_shader_path);

   if (vertex_shader.empty() || geometry_shader.empty() || fragment_shader.empty())
      return false;

   return create_from_string(vertex_shader.c_str(), geometry_shader.c_str(), fragment_shader.c_str());

}

bool Shader::create_from_string(const char* vertex_code, const char* fragment_code)
{
    return compile_shader(vertex_code, fragment_code);
}

bool Shader::create_from_string(const char* vertex_code, const char* geometry_code, const char* fragment_code)
{
   return compile_shader(vertex_code, geometry_code, fragment_code);
}

bool Shader::compile_program()
{
   GLint result = 0;
   GLchar err_log[1024] = { 0 };

   glLinkProgram(m_shader_id);
   glGetProgramiv(m_shader_id, GL_LINK_STATUS, &result);
   if (result != GL_TRUE)
   {
      glGetProgramInfoLog(m_shader_id, sizeof(err_log), NULL, err_log);
      std::cout << "Error linking shaders: " << err_log << std::endl;
      return false;
   }

   glValidateProgram(m_shader_id);
   glGetProgramiv(m_shader_id, GL_VALIDATE_STATUS, &result);
   if (result != GL_TRUE)
   {
      glGetProgramInfoLog(m_shader_id, sizeof(err_log), NULL, err_log);
      std::cout << "Error validating shader program: " << err_log << std::endl;
      return false;
   }

   m_uniform_model_id = glGetUniformLocation(m_shader_id, "model");
   m_uniform_projection_id = glGetUniformLocation(m_shader_id, "projection");
   m_uniform_view_id = glGetUniformLocation(m_shader_id, "view");
   m_uniform_eye_position_id = glGetUniformLocation(m_shader_id, "eye_position");

   m_uniform_directional_light.m_uniform_color_id = glGetUniformLocation(m_shader_id, "directional_light.m_base.m_color");
   m_uniform_directional_light.m_uniform_ambient_intensity_id = glGetUniformLocation(m_shader_id, "directional_light.m_base.m_ambient_intensity");
   m_uniform_directional_light.m_uniform_diffuse_intensity_id = glGetUniformLocation(m_shader_id, "directional_light.m_base.m_diffuse_intensity");
   m_uniform_directional_light.m_uniform_direction_id = glGetUniformLocation(m_shader_id, "directional_light.m_direction");

   m_uniform_specular_intensity_id = glGetUniformLocation(m_shader_id, "material.m_specular_intensity");
   m_uniform_shininess_id = glGetUniformLocation(m_shader_id, "material.m_shininess");

   m_uniform_point_light_count_id = glGetUniformLocation(m_shader_id, "point_light_count");

   for (auto i = 0; i < MAX_POINT_LIGHT_COUNT; ++i)
   {
      char location_buffer[255 /* random value, should be okay */] = { '\0' };

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_base.m_color", i);
      m_uniform_point_lights[i].m_uniform_color_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_base.m_ambient_intensity", i);
      m_uniform_point_lights[i].m_uniform_ambient_intensity_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_base.m_diffuse_intensity", i);
      m_uniform_point_lights[i].m_uniform_diffuse_intensity_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_position", i);
      m_uniform_point_lights[i].m_uniform_position_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_constant", i);
      m_uniform_point_lights[i].m_uniform_constant_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_linear", i);
      m_uniform_point_lights[i].m_uniform_linear_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "point_lights[%d].m_exponent", i);
      m_uniform_point_lights[i].m_uniform_exponent_id = glGetUniformLocation(m_shader_id, location_buffer);
   }

   m_uniform_spot_light_count_id = glGetUniformLocation(m_shader_id, "spot_light_count");

   for (auto i = 0; i < MAX_SPOT_LIGHT_COUNT; ++i)
   {
      char location_buffer[255 /* random value, should be okay */] = { '\0' };

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_base.m_color", i);
      m_uniform_spot_lights[i].m_uniform_color_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_base.m_ambient_intensity", i);
      m_uniform_spot_lights[i].m_uniform_ambient_intensity_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_base.m_diffuse_intensity", i);
      m_uniform_spot_lights[i].m_uniform_diffuse_intensity_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_position", i);
      m_uniform_spot_lights[i].m_uniform_position_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_constant", i);
      m_uniform_spot_lights[i].m_uniform_constant_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_linear", i);
      m_uniform_spot_lights[i].m_uniform_linear_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_base.m_exponent", i);
      m_uniform_spot_lights[i].m_uniform_exponent_id = glGetUniformLocation(m_shader_id, location_buffer);

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_direction", i);
      m_uniform_spot_lights[i].m_uniform_direction_id = glGetUniformLocation(m_shader_id, location_buffer);;

      snprintf(location_buffer, sizeof(location_buffer), "spot_lights[%d].m_edge", i);
      m_uniform_spot_lights[i].m_uniform_edge_id = glGetUniformLocation(m_shader_id, location_buffer);
   }

   m_uniform_texture_id = glGetUniformLocation(m_shader_id, "texture_sampler");
   m_uniform_directional_light_transform_id = glGetUniformLocation(m_shader_id, "directional_light_transform");
   m_uniform_directional_shadow_map_id = glGetUniformLocation(m_shader_id, "directional_shadow_map_sampler");

   m_uniform_omni_light_position_id = glGetUniformLocation(m_shader_id, "light_position");
   m_uniform_far_plane_id = glGetUniformLocation(m_shader_id, "far_plane");

   for (auto i = 0; i < sizeof(m_uniform_light_matrices_id) / sizeof(GLuint); ++i)
   {
      char location_buffer[255 /* random value, should be okay */] = { '\0' };

      snprintf(location_buffer, sizeof(location_buffer), "light_matrices[%d]", i);
      m_uniform_light_matrices_id[i] = glGetUniformLocation(m_shader_id, location_buffer);
   }

   return true;
}

bool Shader::compile_shader(const char* vertex_code, const char* fragment_code)
{
    m_shader_id = glCreateProgram();
    if (!m_shader_id)
    {
        std::cout << "Error creating shader program!" << std::endl;
        return false;
    }

    if (!add_shader(m_shader_id, vertex_code, GL_VERTEX_SHADER))
        return false;

    if (!add_shader(m_shader_id, fragment_code, GL_FRAGMENT_SHADER))
        return false;

    return compile_program();
}

bool Shader::compile_shader(const char* vertex_code, const char* geometry_code, const char* fragment_code)
{
   m_shader_id = glCreateProgram();
   if (!m_shader_id)
   {
      std::cout << "Error creating shader program!" << std::endl;
      return false;
   }

   if (!add_shader(m_shader_id, vertex_code, GL_VERTEX_SHADER))
      return false;

   if (!add_shader(m_shader_id, geometry_code, GL_GEOMETRY_SHADER))
      return false;

   if (!add_shader(m_shader_id, fragment_code, GL_FRAGMENT_SHADER))
      return false;

   return compile_program();
}

bool Shader::add_shader(GLuint program, const char* shader_code, GLenum shader_type)
{
    GLuint shader = glCreateShader(shader_type);

    const GLchar* shader_code_array[1];
    shader_code_array[0] = shader_code;

    GLint code_length[1];
    code_length[0] = (GLint) strlen(shader_code);

    glShaderSource(shader, 1, shader_code_array, code_length);
    glCompileShader(shader);

    GLint result = 0;
    GLchar err_log[1024] = { 0 };

    glGetShaderiv(shader, GL_COMPILE_STATUS, &result);
    if (result != GL_TRUE)
    {
        glGetProgramInfoLog(shader, sizeof(err_log), NULL, err_log);
        std::cout << "Error compiling shaders: " << shader_type << " - " << err_log << std::endl;

        GLint log_length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);

        std::vector<GLchar> info_log(log_length);
        glGetShaderInfoLog(shader, log_length, &log_length, info_log.data());
        std::cerr << info_log.data() << std::endl;

        return false;
    }

    glAttachShader(program, shader);

    return true;
}