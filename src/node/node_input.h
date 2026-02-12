#pragma once

#include <functional>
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
  std::string label;
  bool required = false;

  InputValue value;

  Input();
  Input(InputType type, std::string name, bool required = false);
  Input(InputType type, std::string name, InputValue value,
        bool required = false);

  /// Returns label if exists, otherwise name
  const std::string& DisplayLabel() const;

  /**
   * Whether the input has value for InputTypes allowing empty value.
   * Returns true for other InputTypes
   */
  bool HasValue();

  template <typename T>
  T& Value() {
    return std::get<T>(value);
  }

  /// Called after the Input has acknowledged the value change
  std::function<void(Input&)> OnUpdateFn;

  /**
   * NOTE: Currently, value change via UI is notified from Node to Input.
   * This friendship can be removed when the change is notified from Input to
   * the "owner Node"
   */
  friend class Node;

 private:
  /// Raw callback for the value change
  void OnValue(const InputValue& newValue);
};

}  // namespace node
