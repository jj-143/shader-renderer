#include "node.h"

namespace node {

Input::Input() : Input(InputType::Float, "") {}

Input::Input(InputType type, std::string name, InputValue value)
    : type(type), value(value), name(name) {}

Input::Input(InputType type, std::string name) : type(type), name(name) {
  switch (type) {
    case InputType::Float:
      value = 0.0f;
      break;
    case InputType::File:
      value = "";
      break;
    case InputType::Mat4:
      value = glm::mat4{};
      break;
    case InputType::Color4:
      value = glm::vec4{.80, .80, .80, 1};
      break;
    case InputType::Vec3:
      value = glm::vec3{};
      break;
  }
}

}  // namespace node