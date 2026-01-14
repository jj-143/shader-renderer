#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <string>

#include "gl.h"

struct Shader;

namespace renderer {
struct Context;
}

namespace model_viewer {

class Material {
 public:
  bool isValid = false;

  std::shared_ptr<Shader> shader;

  Material(const std::string& vertPath, const std::string& fragPath)
      : vertPath(vertPath), fragPath(fragPath) {}

  void UploadViewModel(const glm::mat4& viewModel) const;

  void UploadViewNormal(const glm::mat3& viewNormal) const;

  void Validate(renderer::Context& ctx);

 private:
  std::string vertPath;
  std::string fragPath;

  GLuint lViewModel = 0;
  GLuint lViewNormal = 0;
};

}  // namespace model_viewer
