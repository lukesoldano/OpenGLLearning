#pragma once

#include <GL/glew.h>

class Texture
{
public:

	Texture() = delete;
	Texture(const char* file_location);
	~Texture();

	bool load_texture();
	bool load_texture_with_alpha();

	void use_texture();
	void free_texture();

private:

	GLuint m_texture_id = 0;
	int m_width = 0;
	int m_height = 0;
	int m_bit_depth = 0;

	const char* m_file_location = nullptr;

};

