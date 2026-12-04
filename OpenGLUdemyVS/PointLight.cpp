#include "PointLight.hpp"

#include "OmniShadowMap.hpp"

PointLight::PointLight(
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
   GLfloat constant,
   GLfloat linear,
   GLfloat exponent
) :
   Light(
      shadow_width,
      shadow_height,
      red,
      green,
      blue,
      ambient_intensity,
      diffuse_intensity
   ),
   m_position({ x_position, y_position, z_position }),
   m_constant(constant),
   m_linear(linear),
   m_exponent(exponent),
   m_far_plane(far_plane)
{
   float aspect_ratio = (float)shadow_width / (float)shadow_height; // ideally should be one, square
   m_light_projection = glm::perspective(glm::radians(90.0f), aspect_ratio, near_plane, far_plane);

   m_shadow_map = new OmniShadowMap();
   m_shadow_map->initialize(shadow_width, shadow_height);
}

void PointLight::use_light(
   GLuint ambient_intensity_location,
   GLuint ambient_color_location,
   GLuint diffuse_intensity_location,
   GLuint position_location,
   GLuint constant_location,
   GLuint linear_location,
   GLuint exponent_location
)
{
   glUniform3f(ambient_color_location, m_color.x, m_color.y, m_color.z);
   glUniform1f(ambient_intensity_location, m_ambient_intensity);
   glUniform1f(diffuse_intensity_location, m_diffuse_intensity);

   glUniform3f(position_location, m_position.x, m_position.y, m_position.z);

   glUniform1f(constant_location, m_constant);
   glUniform1f(linear_location, m_linear);
   glUniform1f(exponent_location, m_exponent);
}

std::vector<glm::mat4>&& PointLight::calculate_light_transform()
{
   // Get the "directional" light projection for each side of the cube
   std::vector<glm::mat4> light_matrices;
   light_matrices.resize(6);

   // Do these in same order as OpenGL expects, +x, -x, +y, -y, +z, -z
   light_matrices[0] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f));
   light_matrices[1] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f));
   light_matrices[2] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
   light_matrices[3] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f));
   light_matrices[4] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f));
   light_matrices[5] = m_light_projection * glm::lookAt(m_position, m_position + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, -1.0f, 0.0f));

   return std::move(light_matrices);
}