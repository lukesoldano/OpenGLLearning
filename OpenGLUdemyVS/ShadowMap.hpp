#pragma once

#include <GL/glew.h>

class ShadowMap
{
public:

   ShadowMap() = default;
   ShadowMap(ShadowMap&) = default;
   ShadowMap(ShadowMap&&) = default;
   ShadowMap& operator=(const ShadowMap&) = default;
   virtual ~ShadowMap();

   virtual bool initialize(GLuint width, GLuint height);

   virtual void write();
   virtual void read(GLenum texture_unit);

   GLuint get_width() { return m_shadow_width; }
   GLuint get_height() { return m_shadow_height; }

protected:

   GLuint m_fbo_id = 0;
   GLuint m_shadow_map_id = 0;

   GLuint m_shadow_width = 0;
   GLuint m_shadow_height = 0;

};

