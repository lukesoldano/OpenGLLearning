#pragma once

#include "Defines.hpp"
#include "DirectionalLight.hpp"
#include "PointLight.hpp"
#include "SpotLight.hpp"

#include <GL\glew.h>

#include <string>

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

	void set_directional_light(DirectionalLight* light);
	void set_point_lights(PointLight* lights, size_t light_count);
	void set_spot_lights(SpotLight* lights, size_t light_count);

	GLuint get_projection_location() { return m_uniform_projection_id; }
	GLuint get_model_location() { return m_uniform_model_id; }
	GLuint get_view_location() { return m_uniform_view_id; }
	GLuint get_eye_position_location() { return m_uniform_eye_position_id; }

	GLuint get_ambient_intensity_location() { return m_uniform_directional_light.m_uniform_ambient_intensity_id; }
	GLuint get_ambient_color_location() { return m_uniform_directional_light.m_uniform_color_id; }

	GLuint get_diffuse_intensity_location() { return m_uniform_directional_light.m_uniform_diffuse_intensity_id; }
	GLuint get_direction_location() { return m_uniform_directional_light.m_uniform_direction_id; }

	GLuint get_specular_intensity_location() { return m_uniform_specular_intensity_id; }
	GLuint get_shininess_location() { return m_uniform_shininess_id; }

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
	GLuint m_uniform_eye_position_id = 0;

	GLuint m_uniform_specular_intensity_id = 0;
	GLuint m_uniform_shininess_id = 0;

	struct
	{
		GLuint m_uniform_color_id = 0;
		GLuint m_uniform_ambient_intensity_id = 0;
		GLuint m_uniform_diffuse_intensity_id = 0;
		GLuint m_uniform_direction_id = 0;

	} m_uniform_directional_light;

	GLuint m_uniform_point_light_count_id = 0;

	size_t m_point_light_count = 0;
	struct
	{
		GLuint m_uniform_color_id = 0;
		GLuint m_uniform_ambient_intensity_id = 0;
		GLuint m_uniform_diffuse_intensity_id = 0;
		GLuint m_uniform_position_id = 0;
		GLuint m_uniform_constant_id = 0;
		GLuint m_uniform_linear_id = 0;
		GLuint m_uniform_exponent_id = 0;

	} m_uniform_point_lights[MAX_POINT_LIGHT_COUNT];

	GLuint m_uniform_spot_light_count_id = 0;

	size_t m_spot_light_count = 0;
	struct
	{
		GLuint m_uniform_color_id = 0;
		GLuint m_uniform_ambient_intensity_id = 0;
		GLuint m_uniform_diffuse_intensity_id = 0;
		GLuint m_uniform_position_id = 0;
		GLuint m_uniform_constant_id = 0;
		GLuint m_uniform_linear_id = 0;
		GLuint m_uniform_exponent_id = 0;
		GLuint m_uniform_direction_id = 0;
		GLuint m_uniform_edge_id = 0;

	} m_uniform_spot_lights[MAX_SPOT_LIGHT_COUNT];

	bool compile_shader(const char* vertex_code, const char* fragment_code);
	bool add_shader(GLuint program, const char* shader_code, GLenum shader_type);

};

