#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Light
{
public:

   Light(
      GLfloat red, 
      GLfloat green, 
      GLfloat blue, 
      GLfloat ambient_intensity,
      GLfloat x_direction,
      GLfloat y_direction,
      GLfloat z_direction,
      GLfloat diffuse_intensity
   );

   Light() = default;
   Light(Light&) = default;
   Light(Light&&) = default;
   Light& operator=(const Light&) = default;
   virtual ~Light() = default;

   void use_light(
      GLuint ambient_intensity_location, 
      GLuint ambient_color_location,
      GLuint diffuse_intensity_location,
      GLuint direction_location
   );

private:

   // ambient lighting
   glm::vec3 m_color = { 1.0f, 1.0f, 1.0f }; // how much of the color should be shown (all)
   GLfloat m_ambient_intensity = 1.0f; // max brightness

   // diffuse lighting
   // no position required (directional light), -1 selected so at least one non-zero value
   glm::vec3 m_direction = { 0.0f, -1.0f, 0.0f };
   GLfloat m_diffuse_intensity = 0.0f;
};

