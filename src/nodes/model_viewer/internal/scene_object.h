#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>

#include "node_input.h"

namespace model_viewer {

class Material;
class Mesh;

class Transform {
 public:
  glm::vec3 position{0, 0, 0};
  glm::quat rotation = glm::quat(glm::vec3{});
  glm::vec3 scale{1, 1, 1};

  const glm::mat4& ModelMatrix();

  const glm::mat3& NormalMatrix();

  /**
   * Should be called after modifying properties directly, to update the model
   * matrix.
   *
   * This is just a temporary measure to not implement all the getters/setters.
   */
  void NeedUpdate();

  void Rotate(float deg, const glm::vec3& axis, bool global = false);

  void SetTransform(const glm::mat4& transform);

 private:
  glm::mat4 modelMatrix;
  glm::mat3 normalMatrix;

  bool isDirty = true;

  void Update();
};

class SceneObject {
 public:
  std::string name;

  Transform transform;

  std::shared_ptr<Material> material;

  std::shared_ptr<Mesh> GetMesh() const { return mesh; }

  void SetMesh(std::shared_ptr<Mesh> mesh);

 private:
  std::shared_ptr<Mesh> mesh;
};

}  // namespace model_viewer
