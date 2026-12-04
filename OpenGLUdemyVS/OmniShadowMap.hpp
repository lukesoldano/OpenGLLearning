#pragma once

#include "ShadowMap.hpp"

class OmniShadowMap : public ShadowMap
{
public:

   OmniShadowMap() = default;
   OmniShadowMap(OmniShadowMap&) = default;
   OmniShadowMap(OmniShadowMap&&) = default;
   OmniShadowMap& operator=(const OmniShadowMap&) = default;
   virtual ~OmniShadowMap() = default;

   bool initialize(GLuint width, GLuint height) override;

   void write() override;
   void read(GLenum texture_unit) override;

};

