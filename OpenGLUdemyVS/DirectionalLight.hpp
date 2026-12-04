#pragma once

#include "Light.hpp"

class DirectionalLight : public Light
{
public:

   DirectionalLight(
      GLuint shadow_width,
      GLuint shadow_height,
      GLfloat red,
      GLfloat green,
      GLfloat blue,
      GLfloat ambient_intensity,
      GLfloat diffuse_intensity,
      GLfloat x_direction,
      GLfloat y_direction,
      GLfloat z_direction
   );

   DirectionalLight() = default;
   DirectionalLight(const DirectionalLight&) = default;
   DirectionalLight(DirectionalLight&&) = default;
   DirectionalLight& operator=(const DirectionalLight&) = default;
   virtual ~DirectionalLight() = default;

   void use_light(
      GLuint ambient_intensity_location,
      GLuint ambient_color_location,
      GLuint diffuse_intensity_location,
      GLuint direction_location
   );

   glm::mat4 calculate_light_transform();

private:

   glm::vec3 m_direction = { 0.0f, -1.0f, 0.0f };

};

