#pragma once

#include <glm/glm.hpp>
#include <string>
#include <variant>

namespace node {

enum class InputType { File, Float, Mat4, Color4, Vec3 };

using InputValue =
    std::variant<std::string, float, glm::mat4, glm::vec4, glm::vec3>;

class Input {
 public:
  InputType type;
  std::string name;
  bool required = false;

  InputValue value;

  Input();
  Input(InputType type, std::string name, bool required = false);
  Input(InputType type, std::string name, InputValue value,
        bool required = false);

  /**
   * Whether the input has value for InputTypes allowing empty value.
   * Returns true for other InputTypes
   */
  bool HasValue();

  template <typename T>
  T& Value() {
    return std::get<T>(value);
  }
};

}  // namespace node
