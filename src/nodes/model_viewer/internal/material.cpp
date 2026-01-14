#include "material.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "gl.h"
#include "render_context.h"
#include "shader.h"
#include "shader_manager.h"

namespace model_viewer {

void Material::UploadViewModel(const glm::mat4& viewModel) const {
  glUniformMatrix4fv(lViewModel, 1, GL_FALSE, glm::value_ptr(viewModel));
}

void Material::UploadViewNormal(const glm::mat3& viewNormal) const {
  glUniformMatrix3fv(lViewNormal, 1, GL_FALSE, glm::value_ptr(viewNormal));
}

void Material::Validate(renderer::Context& ctx) {
  isValid = false;

  shader = ctx.shaderManager.GetVertFragShader(vertPath, fragPath);

  if (!shader) return;

  isValid = true;
  auto program = shader->program;

  lViewModel = glGetUniformLocation(program, "viewModel");
  lViewNormal = glGetUniformLocation(program, "viewNormal");
}

}  // namespace model_viewer
