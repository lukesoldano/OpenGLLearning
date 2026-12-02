#include "Light.hpp"

Light::Light(
   GLfloat red,
   GLfloat green,
   GLfloat blue,
   GLfloat ambient_intensity,
   GLfloat diffuse_intensity
) :
   m_color({red, green, blue}),
   m_ambient_intensity(ambient_intensity),
   m_diffuse_intensity(diffuse_intensity)
{

}
