#include "Shader.hpp"

#include <stdio.h>
#include <iostream>
#include <fstream>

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

bool Shader::create_from_files(const char* vertex_shader_path, const char* fragment_shader_path)
{
    std::string vertex_shader = read_file(vertex_shader_path);
    std::string fragment_shader = read_file(fragment_shader_path);

    if (vertex_shader.empty() || fragment_shader.empty())
        return false;

    return create_from_string(vertex_shader.c_str(), fragment_shader.c_str());

}

bool Shader::create_from_string(const char* vertex_code, const char* fragment_code)
{
    return compile_shader(vertex_code, fragment_code);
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

    m_uniform_ambient_intensity_id = glGetUniformLocation(m_shader_id, "directional_light.m_ambient_intensity");
    m_uniform_ambient_color_id = glGetUniformLocation(m_shader_id, "directional_light.m_color");
    
    m_uniform_diffuse_intensity_id = glGetUniformLocation(m_shader_id, "directional_light.m_diffuse_intensity");
    m_uniform_direction_id = glGetUniformLocation(m_shader_id, "directional_light.m_direction");

    m_uniform_specular_intensity_id = glGetUniformLocation(m_shader_id, "material.m_specular_intensity");
    m_uniform_shininess = glGetUniformLocation(m_shader_id, "material.m_shininess");

    return true;
}

bool Shader::add_shader(GLuint program, const char* shader_code, GLenum shader_type)
{
    GLuint shader = glCreateShader(shader_type);

    const GLchar* shader_code_array[1];
    shader_code_array[0] = shader_code;

    GLint code_length[1];
    code_length[0] = strlen(shader_code);

    glShaderSource(shader, 1, shader_code_array, code_length);
    glCompileShader(shader);

    GLint result = 0;
    GLchar err_log[1024] = { 0 };

    glGetShaderiv(shader, GL_COMPILE_STATUS, &result);
    if (result != GL_TRUE)
    {
        glGetProgramInfoLog(shader, sizeof(err_log), NULL, err_log);
        std::cout << "Error compiling shaders: " << shader_type << " - " << err_log << std::endl;
        return false;
    }

    glAttachShader(program, shader);

    return true;
}