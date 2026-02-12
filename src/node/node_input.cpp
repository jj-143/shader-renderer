#include "node.h"

namespace node {

Input::Input() : Input(InputType::Float, "") {}

Input::Input(InputType type, std::string name, InputValue value, bool required)
    : type(type), value(value), name(name), required(required) {}

Input::Input(InputType type, std::string name, bool required)
    : type(type), name(name), required(required) {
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

const std::string& Input::DisplayLabel() const {
  return !label.empty() ? label : name;
}

bool Input::HasValue() {
  /// NOTE: Currently, only InputType::File allows empty value (empty string).
  if (type != InputType::File) return true;

  return !Value<std::string>().empty();
}

void Input::OnValue(const InputValue& newValue) {
  value = newValue;

  if (OnUpdateFn) OnUpdateFn(*this);
}

}  // namespace node
