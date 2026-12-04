#include "ShadowMap.hpp"

#include <iostream>

ShadowMap::~ShadowMap()
{
   if (m_fbo_id != 0)
   {
      glDeleteFramebuffers(1, &m_fbo_id);
   }

   if (m_shadow_map_id != 0)
   {
      glDeleteTextures(1, &m_shadow_map_id);
   }
}

bool ShadowMap::initialize(GLuint width, GLuint height)
{
   m_shadow_width = width;
   m_shadow_height = height;

   // A frame buffer is effectively a 'screen', every render you see on your monitor was a frame buffer
   glGenFramebuffers(1, &m_fbo_id);

   glGenTextures(1, &m_shadow_map_id);
   glBindTexture(GL_TEXTURE_2D, m_shadow_map_id);
   glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, m_shadow_width, m_shadow_height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER); // Don't want GL_REPEAT, want border per notes, prevents oversampling
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
   float border_color[] = {1.0f, 1.0f, 1.0f, 1.0f}; // Everything we look at will be in front
   glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border_color);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Blobby if we use GL_LINEAR, nearest is blockier
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // Due to resolution of texture being different than scene, can fix by increasing res of shadow map

   glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_id);

   // Render to texture 2d (not screen)
   glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_shadow_map_id, 0 /* mip map level */);

   // Don't use color (won't draw or read from color attachments)
   glDrawBuffer(GL_NONE);
   glReadBuffer(GL_NONE);

   GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
   if (status != GL_FRAMEBUFFER_COMPLETE)
   {
      std::cout << "ShadowMap::initialize failed to create frame buffer with error: " << status << std::endl;
      return false;
   }

   // Unbind
   glBindFramebuffer(GL_FRAMEBUFFER, 0);

   return true;
}

void ShadowMap::write()
{
   glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_id);
}

void ShadowMap::read(GLenum texture_unit)
{
   glActiveTexture(texture_unit);
   glBindTexture(GL_TEXTURE_2D, m_shadow_map_id);
}
