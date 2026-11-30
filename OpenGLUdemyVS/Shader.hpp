#pragma once

#include <string>

#include <GL\glew.h>

class ShaderContext
{
public:

	ShaderContext() = default;
	~ShaderContext() { glUseProgram(0); }

};

class Shader
{
public:

	Shader() = default;
	virtual ~Shader();

	ShaderContext use_shader();
	void clear_shader();

	bool create_from_files(const char* vertex_shader_path, const char* fragment_shader_path);
	bool create_from_string(const char* vertex_code, const char* fragment_code);

	GLuint get_projection_location() { return m_uniform_projection_id; }
	GLuint get_model_location() { return m_uniform_model_id; }
	GLuint get_view_location() { return m_uniform_view_id; }

private:

	GLuint m_shader_id = 0;

	// Notes from lession
	// Three main uniforms: view, model, and projection
	// Model coordinates = Coordinates based around model, built around 0,0 
	// World coordinates = Where model points actually are in the world
	// Model matrix = Convert from model coordinates to world coordinates
	// View matrix = ?
	// Projection matrix = Convert from camera space to screen space 
	GLuint m_uniform_projection_id = 0;
	GLuint m_uniform_model_id = 0;
	GLuint m_uniform_view_id = 0;

	bool compile_shader(const char* vertex_code, const char* fragment_code);
	bool add_shader(GLuint program, const char* shader_code, GLenum shader_type);

};

