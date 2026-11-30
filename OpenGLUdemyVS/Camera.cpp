#include "Camera.hpp"

#include <GLFW/glfw3.h>

Camera::Camera(
	glm::vec3 initial_position, 
	glm::vec3 initial_up, 
	GLfloat initial_yaw, 
	GLfloat initial_pitch,
	GLfloat initial_movement_speed,
	GLfloat initial_turn_speed
) :
	m_position(initial_position),
	m_world_up(initial_up),
	m_yaw(initial_yaw),
	m_pitch(initial_pitch),
	m_movement_speed(initial_movement_speed),
	m_turn_speed(initial_turn_speed)
{
	update();
}

void Camera::key_control(const bool* keys, GLfloat delta_time)
{
	if (keys[GLFW_KEY_W])
		m_position += m_front * m_movement_speed * delta_time;

	if (keys[GLFW_KEY_S])
		m_position -= m_front * m_movement_speed * delta_time;

	if (keys[GLFW_KEY_A])
		m_position -= m_right * m_movement_speed * delta_time;

	if (keys[GLFW_KEY_D])
		m_position += m_right * m_movement_speed * delta_time;
}

void Camera::mouse_control(GLfloat x_change, GLfloat y_change)
{
	x_change *= m_turn_speed;
	y_change *= m_turn_speed;

	m_yaw += x_change;
	m_pitch += y_change;

	if (m_pitch > 89.0f)
		m_pitch = 89.0f;

	if (m_pitch < -89.0f)
		m_pitch = -89.0f;

	update();
}

glm::mat4 Camera::calculate_view_matrix()
{
	return glm::lookAt(m_position, m_position + m_front, m_up);
}

void Camera::update()
{
	m_front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
	m_front.y = sin(glm::radians(m_pitch));
	m_front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
	m_front = glm::normalize(m_front);

	m_right = glm::normalize(glm::cross(m_front, m_world_up));
	m_up = glm::normalize(glm::cross(m_right, m_front));
}