#include "Light.hpp"

Light::Light(
   GLfloat red,
   GLfloat green,
   GLfloat blue,
   GLfloat ambient_intensity,
   GLfloat x_direction,
   GLfloat y_direction,
   GLfloat z_direction,
   GLfloat diffuse_intensity
) :
   m_color({red, green, blue}),
   m_ambient_intensity(ambient_intensity),
   m_direction({x_direction, y_direction, z_direction}),
   m_diffuse_intensity(diffuse_intensity)
{

}

void Light::use_light(
   GLuint ambient_intensity_location,
   GLuint ambient_color_location,
   GLuint diffuse_intensity_location,
   GLuint direction_location
)
{
   glUniform3f(ambient_color_location, m_color.x, m_color.y, m_color.z);
   glUniform1f(ambient_intensity_location, m_ambient_intensity);

   glUniform3f(direction_location, m_direction.x, m_direction.y, m_direction.z);
   glUniform1f(diffuse_intensity_location, m_diffuse_intensity);
}