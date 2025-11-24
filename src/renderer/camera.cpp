#include "camera.h"

#include <glm/gtc/matrix_transform.hpp>

Camera::Camera() {}

void Camera::SetAspectRatio(float aspect) {
  this->aspect = aspect;
  UpdateLens();
}

void Camera::SetFov(float fov) {
  this->fov = fov;
  UpdateLens();
}

void Camera::Reset() {
  position = defaultPosition;
  rotation = defaultRotation;
  UpdateTransform();
}

void Camera::UpdateTransform() {
  const float theta = glm::radians(rotation.z);
  const float phi = glm::radians(rotation.y);

  forwards = {glm::cos(theta) * glm::cos(phi), glm::sin(theta) * glm::cos(phi),
              glm::sin(phi)};
  right = glm::normalize(glm::cross(forwards, globalUp));
  up = glm::normalize(glm::cross(right, forwards));
  view = glm::lookAt(position, position + forwards, up);
}

void Camera::UpdateLens() {
  projection = glm::perspective(glm::radians(fov), aspect, 0.01f, 100.0f);
}
