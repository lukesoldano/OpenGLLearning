#pragma once

#include <GL\glew.h>

#include <string>

class Mesh
{
public:

	Mesh(std::string&& debug_name);
	virtual ~Mesh();

	void create_mesh(GLfloat* vertices, unsigned int* indices, size_t num_vertices, size_t num_indices);
	void render_mesh();
	void clear_mesh();

private:

	std::string m_debug_name;

	GLuint m_VAO_id = 0;
	GLuint m_VBO_id = 0;
	GLuint m_EBO_id = 0;

	GLsizei m_index_count = 0;

};

