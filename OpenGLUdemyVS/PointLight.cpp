#include "PointLight.hpp"

PointLight::PointLight(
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
      red,
      green,
      blue,
      ambient_intensity,
      diffuse_intensity
   ),
   m_position({ x_position, y_position, z_position }),
   m_constant(constant),
   m_linear(linear),
   m_exponent(exponent)
{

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