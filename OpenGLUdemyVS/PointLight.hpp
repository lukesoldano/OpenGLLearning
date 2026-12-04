#pragma once

#include "Light.hpp"

#include <vector>

class PointLight : public Light
{
public:

   PointLight(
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
   );

   PointLight() = default;
   PointLight(const PointLight&) = default;
   PointLight(PointLight&&) = default;
   PointLight& operator=(const PointLight&) = default;
   virtual ~PointLight() = default;

   void use_light(
      GLuint ambient_intensity_location,
      GLuint ambient_color_location,
      GLuint diffuse_intensity_location,
      GLuint position_location,
      GLuint constant_location,
      GLuint linear_location,
      GLuint exponent_location
   );

   std::vector<glm::mat4>&& calculate_light_transform(); // 6 entries - 1 per osm side

   glm::vec3 get_position() { return m_position; }
   GLfloat get_far_plane() { return m_far_plane; }

protected:

   glm::vec3 m_position;
   GLfloat m_constant = 1.0f;
   GLfloat m_linear = 0.0f;
   GLfloat m_exponent = 0.0f;

   GLfloat m_far_plane = 0.0f;

};

