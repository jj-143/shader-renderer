#include "import_mesh.h"

#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <assimp/Importer.hpp>
#include <cstddef>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "mesh.h"
#include "ops.h"

namespace {

using namespace model_viewer;
using MeshResult = std::shared_ptr<Mesh>;

std::vector<MeshResult> ParseScene(const aiScene* scene);

}  // namespace

namespace model_viewer {

std::vector<std::shared_ptr<Mesh>> ImportMesh(const std::string& path) {
  Assimp::Importer importer;

  auto flags = aiProcess_Triangulate | aiProcess_CalcTangentSpace |
               aiProcess_GlobalScale;

  const aiScene* scene = importer.ReadFile(path, flags);

  if (!scene || !scene->mRootNode ||
      scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) {
    ops::ReportError("[ImportMesh] - Parse Error: {}",
                     importer.GetErrorString());
    return {};
  }

  return ParseScene(scene);
}

}  // namespace model_viewer

namespace {

using namespace model_viewer;

glm::mat4 Mat4(const aiMatrix4x4& mat) {
  // Row-major to column-major
  glm::mat4 transform = {
      mat.a1, mat.b1, mat.c1, mat.d1,  //
      mat.a2, mat.b2, mat.c2, mat.d2,  //
      mat.a3, mat.b3, mat.c3, mat.d3,  //
      mat.a4, mat.b4, mat.c4, mat.d4,  //
  };
  return transform;
}

glm::vec2 Vec2(const aiVector3D* vec) {
  if (!vec) return {};
  return {vec->x, vec->y};
}

glm::vec3 Vec3(const aiVector3D* vec) {
  if (!vec) return {};
  return {vec->x, vec->y, vec->z};
}

std::shared_ptr<Mesh> BuildMesh(const aiMesh* mesh,
                                const glm::mat4& transform) {
  std::shared_ptr<Mesh> result = std::make_shared<Mesh>();

  // For reporting
  bool anyIncompleteVertex = false;

  // Vertex data
  for (std::size_t i = 0; i < mesh->mNumVertices; ++i) {
    const aiVector3D* vp = &mesh->mVertices[i];
    const aiVector3D* vn = &mesh->mNormals[i];
    const aiVector3D* vtan = &mesh->mTangents[i];
    const aiVector3D* vuv = &mesh->mTextureCoords[0][i];  // 1st UV only

    bool hasEmptyTanOrUVs = !mesh->mTangents || !mesh->mTextureCoords[0];

    if (hasEmptyTanOrUVs) {
      result->vertices.emplace_back(Vec3(vp), Vec3(vn), glm::vec2{});
    } else {
      result->vertices.emplace_back(Vec3(vp), Vec3(vn), Vec3(vtan), Vec2(vuv));
    }

    anyIncompleteVertex |= hasEmptyTanOrUVs;
  }

  // Indices
  for (std::size_t iFace = 0; iFace < mesh->mNumFaces; ++iFace) {
    const aiFace* face = &mesh->mFaces[iFace];

    for (std::size_t i = 0; i < face->mNumIndices; ++i) {
      result->indices.push_back(face->mIndices[i]);
    }
  }

  if (anyIncompleteVertex) {
    ops::Report("[Warning] Mesh \"{}\" has empty vertex data (tangent, or UV)",
                mesh->mName.C_Str());
  }

  result->transformMatrix = transform;

  return result;
}

/// Recursively 'build mesh' for aiNode tree
void ParseNode(const aiNode* node, const aiScene* scene,
               std::vector<MeshResult>& result,
               const glm::mat4& parentTransform = {1}) {
  glm::mat4 transform = parentTransform * Mat4(node->mTransformation);

  // Mesh from this
  for (std::size_t i = 0; i < node->mNumMeshes; ++i) {
    const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
    result.push_back(BuildMesh(mesh, transform));
  }

  // From its children
  for (std::size_t i = 0; i < node->mNumChildren; ++i) {
    ParseNode(node->mChildren[i], scene, result, transform);
  }
}

std::vector<MeshResult> ParseScene(const aiScene* scene) {
  std::vector<MeshResult> result;

  ParseNode(scene->mRootNode, scene, result);

  return result;
}

}  // namespace
