#include "OmniShadowMap.hpp"

#include <iostream>

bool OmniShadowMap::initialize(GLuint width, GLuint height)
{
   m_shadow_width = width;
   m_shadow_height = height;

   glGenFramebuffers(1, &m_fbo_id);

   glGenTextures(1, &m_shadow_map_id);
   glBindTexture(GL_TEXTURE_CUBE_MAP, m_shadow_map_id);

   // 6 sides to a cube
   for (auto i = 0; i < 6; ++i)
   {
      // Hex defines for cube sides are one after another
      glTexImage2D(
         GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 
         0, 
         GL_DEPTH_COMPONENT, 
         m_shadow_width, 
         m_shadow_height, 
         0, 
         GL_DEPTH_COMPONENT, 
         GL_FLOAT, 
         nullptr
      );
   }

   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R /* z */, GL_CLAMP_TO_EDGE);

   glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_id);
   glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_shadow_map_id, 0);

   glDrawBuffer(GL_NONE);
   glReadBuffer(GL_NONE);

   GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
   if (status != GL_FRAMEBUFFER_COMPLETE)
   {
      std::cout << "ShadowMap::initialize failed to create frame buffer with error: " << status << std::endl;
      return false;
   }

   // Unbind
   //glBindFramebuffer(GL_FRAMEBUFFER, 0);

   return true;
}

void OmniShadowMap::write()
{
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_fbo_id);
}

void OmniShadowMap::read(GLenum texture_unit)
{
   glActiveTexture(texture_unit);
   glBindTexture(GL_TEXTURE_CUBE_MAP, m_shadow_map_id);
}