#pragma once

#include "Mesh.hpp"
#include "Texture.hpp"

#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <vector>
#include <string>

class Model
{
public:

   Model() = default;
   Model(const Model&) = default;
   Model(Model&&) = default;
   Model& operator=(const Model&) = default;
   virtual ~Model() = default;

   bool load_model(const std::string& file_name);
   void render_model();
   void clear_model();

private:

   void load_node(aiNode* node, const aiScene* scene);
   void load_mesh(aiMesh* mesh, const aiScene* scene);
   void load_materials(const aiScene* scene);

   std::vector<Mesh*> m_meshes;
   std::vector<Texture*> m_textures;
   std::vector<size_t> m_mesh_to_texture;

};

