#include "DirectionalLight.hpp"

DirectionalLight::DirectionalLight(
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
) :
   Light(
      shadow_width,
      shadow_height,
      red,
      green,
      blue,
      ambient_intensity,
      diffuse_intensity
   ),
   m_direction({ x_direction, y_direction, z_direction })
{
   m_shadow_map = new ShadowMap();
   m_shadow_map->initialize(shadow_width, shadow_height);

   // left to right, top to bottom, front to back (planes)
   // Our stage is about 10x10, so if we go 40x40 we should be okay
   m_light_projection = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
}

void DirectionalLight::use_light(
   GLuint ambient_intensity_location,
   GLuint ambient_color_location,
   GLuint diffuse_intensity_location,
   GLuint direction_location
)
{
   glUniform3f(ambient_color_location, m_color.x, m_color.y, m_color.z);
   glUniform1f(ambient_intensity_location, m_ambient_intensity);
   glUniform1f(diffuse_intensity_location, m_diffuse_intensity);
   
   glUniform3f(direction_location, m_direction.x, m_direction.y, m_direction.z);
}

glm::mat4 DirectionalLight::calculate_light_transform()
{
   // Combine projection and view, normally we don't do these together
   return m_light_projection * glm::lookAt(
      -m_direction /* opposite of light dir */, 
      glm::vec3(0.0f, 0.0f, 0.0f) /* origin */,
      glm::vec3(0.0f, 1.0f, 0.0f) /* always accurate unless looking straight up or straight down, then z should be 1.0f not y*/
   );
}
