#pragma once

#include <GL\glew.h>
#include <GLFW\glfw3.h>

#include <string>

constexpr size_t NUM_USER_KEYS = 1024;

class Window
{
public:

	Window();
	Window(std::string&& window_name, GLint width_px, GLint height_px);
	~Window();

	int initialize();

	bool should_close() { return glfwWindowShouldClose(m_window); }

	const bool* get_keys() const { return m_keys; }
	GLdouble get_cursor_x_change();
	GLdouble get_cursor_y_change();

	void swap_buffers() { glfwSwapBuffers(m_window); }

	GLint get_buffer_width() { return m_buffer_width; }
	GLint get_buffer_height() { return m_buffer_height; }

private:

	void create_callbacks();
	static void handle_keys(GLFWwindow* window, int key, int code, int action, int mode);
	static void handle_mouse(GLFWwindow* window, double x_position, double y_position);

	const std::string m_window_name = "My Window";

	const GLint m_width_px = 800;
	const GLint m_height_px = 600;

	GLint m_buffer_width = 800;
	GLint m_buffer_height = 600;

	GLFWwindow* m_window = nullptr;

	bool m_keys[NUM_USER_KEYS];
	GLdouble m_xy_positions[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // lastx, lasty, xchange, ychange
	bool m_mouse_first_moved = true;
};

