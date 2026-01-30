#include "scene_object.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>
#include <glm/gtx/quaternion.hpp>  // toMat4

#include "mesh.h"

namespace {

const glm::mat4 YupToZup =
    glm::rotate(glm::mat4{1}, glm::radians(90.f), glm::vec3{1, 0, 0});

const glm::mat4 AxisConversion = YupToZup;

}  // namespace

namespace model_viewer {

const glm::mat4& Transform::ModelMatrix() {
  if (isDirty) Update();
  return modelMatrix;
}

const glm::mat3& Transform::NormalMatrix() {
  if (isDirty) Update();
  return normalMatrix;
}

void Transform::NeedUpdate() { isDirty = true; }

void Transform::Rotate(float deg, const glm::vec3& axis, bool global) {
  glm::quat Q = glm::angleAxis(glm::radians(deg), glm::normalize(axis));

  if (global) {
    rotation = Q * rotation;
  } else {
    rotation = rotation * Q;
  }

  isDirty = true;
}

void Transform::SetTransform(const glm::mat4& transform) {
  glm::vec3 _skew;
  glm::vec4 _perspective;

  glm::decompose(AxisConversion * transform, scale, rotation, position, _skew,
                 _perspective);

  isDirty = true;
}

void Transform::Update() {
  auto T = glm::translate(glm::mat4(1.0f), position);
  auto R = glm::toMat4(rotation);
  auto S = glm::scale(glm::mat4(1.0f), scale);

  modelMatrix = T * R * S;
  normalMatrix = glm::inverseTranspose(glm::mat3(modelMatrix));

  isDirty = false;
}

void SceneObject::SetMesh(std::shared_ptr<Mesh> mesh) {
  this->mesh = mesh;

  if (!mesh) return;

  transform.SetTransform(mesh->transformMatrix);
}

}  // namespace model_viewer
