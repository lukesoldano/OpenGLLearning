#pragma once

#include <GL/glew.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:

	Camera() = default;

	Camera(
		glm::vec3 initial_position, 
		glm::vec3 initial_up, 
		GLfloat initial_yaw, 
		GLfloat initial_pitch,
		GLfloat initial_movement_speed,
		GLfloat initial_turn_speed
	);

	void key_control(const bool* keys, GLfloat delta_time);
	void mouse_control(GLfloat x_change, GLfloat y_change);

	glm::vec3 get_position() { return m_position; }
	glm::vec3 get_direction() { return glm::normalize(m_front); }

	glm::mat4 calculate_view_matrix();

private:

	void update();

	glm::vec3 m_position = { 0.0f, 0.0f, 0.0f };
	glm::vec3 m_front = { 0.0f, 0.0f, -1.0f };
	glm::vec3 m_up = { 0.0f, 0.0f, 0.0f };
	glm::vec3 m_right = { 0.0f, 0.0f, 0.0f };

	glm::vec3 m_world_up = { 0.0f, 0.0f, 0.0f };

	GLfloat m_yaw = 0.0f;
	GLfloat m_pitch = 0.0f;

	GLfloat m_movement_speed = 0.0f;
	GLfloat m_turn_speed = 0.0f;
};

