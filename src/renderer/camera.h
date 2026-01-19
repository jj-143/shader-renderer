#pragma once

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

class Camera {
 public:
  enum class Mode { Normal, Walk };

  glm::vec3 position{};
  glm::vec3 rotation{0, 0, 90};

  glm::vec3 defaultPosition{};
  glm::vec3 defaultRotation{0, 0, 90};  // +Y forward, +X right, +Z up

  glm::vec3 forwards{};
  glm::vec3 right{};
  glm::vec3 up{};
  glm::mat4 view{};
  glm::mat4 projection{};

  glm::vec3 globalUp{0, 0, 1};

  Camera();

  inline bool IsWalkMode() { return mode == Mode::Walk; }
  inline bool IsNormalMode() { return mode == Mode::Normal; }

  inline float GetAspectRatio() { return aspect; }

  void SetAspectRatio(float aspect);

  void SetFov(float fov);

  /// Reset position & rotation to default values
  void Reset();

  void UpdateTransform();

  Mode mode = Mode::Normal;

  NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Camera, position, rotation,
                                              defaultPosition, defaultRotation,
                                              fov)

 private:
  float fov = 70.f;
  float aspect = 1.0f;

  void UpdateLens();
};
