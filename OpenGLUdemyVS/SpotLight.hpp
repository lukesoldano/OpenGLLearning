#pragma once

#include "PointLight.hpp"

class SpotLight : public PointLight
{
public:

   SpotLight(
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
   );

   SpotLight() = default;
   SpotLight(const SpotLight&) = default;
   SpotLight(SpotLight&&) = default;
   SpotLight& operator=(const SpotLight&) = default;
   virtual ~SpotLight() = default;

   void use_light(
      GLuint ambient_intensity_location,
      GLuint ambient_color_location,
      GLuint diffuse_intensity_location,
      GLuint position_location,
      GLuint direction_location,
      GLuint constant_location,
      GLuint linear_location,
      GLuint exponent_location,
      GLuint edge_location
   );

   void set_flash(glm::vec3 position, glm::vec3 direction);

private:

   glm::vec3 m_direction = { 0.0f, -1.0f, 0.0f };

   GLfloat m_edge = 0.0f; // edge of light
   GLfloat m_processed_edge = 0.0f;
};

