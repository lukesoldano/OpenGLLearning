#include "Material.hpp"

Material::Material(GLfloat specular_intensity, GLfloat shininess) :
   m_specular_intensity(specular_intensity),
   m_shininess(shininess)
{

}

void Material::use_material(GLuint specular_intensity_location, GLuint shininess_location)
{
   glUniform1f(specular_intensity_location, m_specular_intensity);
   glUniform1f(shininess_location, m_shininess);
}