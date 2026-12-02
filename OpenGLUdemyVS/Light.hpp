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
      GLfloat diffuse_intensity
   );

   Light() = default;
   Light(Light&) = default;
   Light(Light&&) = default;
   Light& operator=(const Light&) = default;
   virtual ~Light() = default;

   // removed use_light here, this is crap design, sticking to lecture, but this is just a data struct now

protected:

   // ambient lighting
   glm::vec3 m_color = { 1.0f, 1.0f, 1.0f }; // how much of the color should be shown (all)
   GLfloat m_ambient_intensity = 1.0f; // max brightness

   // diffuse lighting
   // no position required (directional light), -1 selected so at least one non-zero value
   GLfloat m_diffuse_intensity = 0.0f;
};

