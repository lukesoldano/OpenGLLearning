#include "Model.hpp"

#include <assimp/Importer.hpp>

#include <iostream>

bool Model::load_model(const std::string& file_name)
{
   Assimp::Importer importer;
   const aiScene* scene = importer.ReadFile(
      file_name, 
      aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices
   );

   if (!scene)
   {
      std::cout << "Model::load_model model: " << file_name << " - failed to load with error : " << importer.GetErrorString() << std::endl;
      return false;
   }

   load_node(scene->mRootNode, scene);
   load_materials(scene);

   return true;
}

void Model::load_node(aiNode* node, const aiScene* scene)
{
   for (auto i = 0; i < node->mNumMeshes; ++i)
   {
      load_mesh(scene->mMeshes[node->mMeshes[i]], scene);
   }

   for (auto j = 0; j < node->mNumChildren; ++j)
   {
      load_node(node->mChildren[j], scene);
   }
}

void Model::load_mesh(aiMesh* mesh, const aiScene* scene)
{
   std::vector<GLfloat> vertices;
   std::vector<unsigned int> indices;

   for (auto i = 0; i < mesh->mNumVertices; ++i)
   {
      vertices.insert(vertices.end(), { mesh->mVertices[i].x, mesh->mVertices[i].y , mesh->mVertices[i].z });

      // first texture, check if exists, seems weird, assimp anti-pattern I guess
      if (mesh->mTextureCoords[0])
      {
         vertices.insert(vertices.end(), { mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y });
      }
      else
      {
         vertices.insert(vertices.end(), { 0.0f, 0.0f });
      }

      // Teacher reversed all of the normals because of his "habit" which differs from the norm, this is annoying
      // Reversing normals here so everything else doesn't bork
      vertices.insert(vertices.end(), { -mesh->mNormals[i].x, -mesh->mNormals[i].y , -mesh->mNormals[i].z });
   }

   for (auto j = 0; j < mesh->mNumFaces; ++j)
   {
      const auto& face = mesh->mFaces[j];
      for (auto k = 0; k < face.mNumIndices; ++k)
      {
         indices.push_back(face.mIndices[k]);
      }
   }

   Mesh* new_mesh = new Mesh("assimp_mesh");
   new_mesh->create_mesh(&vertices[0], &indices[0], vertices.size(), indices.size());
   m_meshes.push_back(new_mesh);
   m_mesh_to_texture.push_back(mesh->mMaterialIndex);
}

void Model::load_materials(const aiScene* scene)
{
   m_textures.resize(scene->mNumMaterials);

   for (auto i = 0; i < scene->mNumMaterials; ++i)
   {
      auto* material = scene->mMaterials[i];

      m_textures[i] = nullptr;

      if (material != nullptr && material->GetTextureCount(aiTextureType_DIFFUSE)) // Way material colored if light hitting it (diffuse)
      {
         aiString path;
         if (material->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
         {
            size_t idx = std::string(path.data).rfind("\\");
            std::string file_name = std::string(path.data).substr(idx + 1);

            std::string texture_path = std::string("Textures/") + file_name;

            m_textures[i] = new Texture(texture_path.c_str());

            if (!m_textures[i]->load_texture()) // we will use textures without alpha channels
            {
               std::cout << "Model::load_materials texture: " << texture_path << " - failed to load with error" << std::endl;
               delete m_textures[i];
               m_textures[i] = nullptr;
            }
         }
      }

      if (!m_textures[i])
      {
         m_textures[i] = new Texture("Textures/plain.png");
         m_textures[i]->load_texture_with_alpha();
      }
   }
}

void Model::render_model()
{
   for (auto i = 0; i < m_meshes.size(); ++i)
   {
      size_t material_index = m_mesh_to_texture[i];

      if (material_index < m_textures.size() && m_textures[material_index] != nullptr)
      {
         m_textures[material_index]->use_texture();
      }

      m_meshes[i]->render_mesh();
   }
}

// Dirty, should use smart ptrs, our system is dumb
void Model::clear_model()
{
   for (auto i = 0; i < m_meshes.size(); ++i)
   {
      if (m_meshes[i])
         delete m_meshes[i];
   }

   m_meshes.clear();

   for (auto j = 0; j < m_textures.size(); ++j)
   {
      if (m_textures[j])
         delete m_textures[j];
   }

   m_textures.clear();

   m_mesh_to_texture.clear();
}
