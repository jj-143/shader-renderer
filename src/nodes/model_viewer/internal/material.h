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

class Texture;

class Material {
 public:
  bool isValid = false;

  std::shared_ptr<Shader> shader;

  std::shared_ptr<Texture> tDiffuse;
  std::shared_ptr<Texture> tNormal;
  std::shared_ptr<Texture> tARM;
  std::shared_ptr<Texture> tEmission;

  Material(const std::string& vertPath, const std::string& fragPath)
      : vertPath(vertPath), fragPath(fragPath) {}

  void UploadTextures() const;

  void UploadViewModel(const glm::mat4& viewModel) const;

  void UploadViewNormal(const glm::mat3& viewNormal) const;

  void Validate(renderer::Context& ctx);

 private:
  std::string vertPath;
  std::string fragPath;

  GLuint lViewModel = 0;
  GLuint lViewNormal = 0;

  GLuint lDiffuse = 0;
  GLuint lNormal = 0;
  GLuint lARM = 0;
  GLuint lEmission = 0;

  GLuint lUseDiffuseTexure = 0;
  GLuint lUseNormalTexture = 0;
  GLuint lUseARMTexture = 0;
  GLuint lUseEmissionTexture = 0;
};

}  // namespace model_viewer
