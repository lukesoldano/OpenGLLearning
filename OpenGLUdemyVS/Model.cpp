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

}

void Model::render_model()
{
}

void Model::clear_model()
{
}
