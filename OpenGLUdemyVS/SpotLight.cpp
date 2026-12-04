#include "SpotLight.hpp"

SpotLight::SpotLight(
   GLuint shadow_width,
   GLuint shadow_height,
   GLfloat near_plane,
   GLfloat far_plane,
   GLfloat red,
   GLfloat green,
   GLfloat blue,
   GLfloat ambient_intensity,
   GLfloat diffuse_intensity,
   GLfloat x_position,
   GLfloat y_position,
   GLfloat z_position,
   GLfloat x_direction,
   GLfloat y_direction,
   GLfloat z_direction,
   GLfloat constant,
   GLfloat linear,
   GLfloat exponent,
   GLfloat edge
) :
   PointLight(
      shadow_width,
      shadow_height,
      near_plane,
      far_plane,
      red, 
      green, 
      blue, 
      ambient_intensity, 
      diffuse_intensity, 
      x_position, 
      y_position, 
      z_position, 
      constant, 
      linear, 
      exponent
   ),
   m_direction(glm::normalize(glm::vec3(x_direction, y_direction, z_direction))),
   m_edge(edge),
   m_processed_edge(cosf(glm::radians(m_edge)))
{

}

void SpotLight::use_light(
   GLuint ambient_intensity_location,
   GLuint ambient_color_location,
   GLuint diffuse_intensity_location,
   GLuint position_location,
   GLuint direction_location,
   GLuint constant_location,
   GLuint linear_location,
   GLuint exponent_location,
   GLuint edge_location
)
{
   glUniform3f(ambient_color_location, m_color.x, m_color.y, m_color.z);
   glUniform1f(ambient_intensity_location, m_ambient_intensity);
   glUniform1f(diffuse_intensity_location, m_diffuse_intensity);

   glUniform3f(position_location, m_position.x, m_position.y, m_position.z);
   glUniform1f(constant_location, m_constant);
   glUniform1f(linear_location, m_linear);
   glUniform1f(exponent_location, m_exponent);

   glUniform3f(direction_location, m_direction.x, m_direction.y, m_direction.z);
   glUniform1f(edge_location, m_processed_edge);
}

void SpotLight::set_flash(glm::vec3 position, glm::vec3 direction)
{
   m_position = position;
   m_direction = direction;
}