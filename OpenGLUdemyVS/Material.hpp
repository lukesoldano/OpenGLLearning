#pragma once

#include <GL/glew.h>

class Material
{
public:

   Material() = default;
   Material(GLfloat specular_intensity, GLfloat shininess);
   Material(const Material&) = default;
   Material(Material&&) = default;
   Material& operator =(const Material&) = default;
   virtual ~Material() = default;

   void use_material(GLuint specular_intensity_location, GLuint shininess_location);

private:

   GLfloat m_specular_intensity = 0.0f;
   GLfloat m_shininess = 0.0f;

};

