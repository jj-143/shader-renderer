#include "material.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "gl.h"
#include "render_context.h"
#include "shader.h"
#include "shader_manager.h"
#include "texture.h"

namespace model_viewer {

void Material::UploadTextures() const {
  // Diffuse
  if (tDiffuse) {
    int idx = 0;
    glActiveTexture(GL_TEXTURE0 + idx);
    glBindTexture(GL_TEXTURE_2D, *tDiffuse);
    glUniform1i(lDiffuse, idx);
    glUniform1i(lUseDiffuseTexure, 1);
  } else {
    glUniform1i(lUseDiffuseTexure, 0);
  }

  // Normal
  if (tNormal) {
    int idx = 1;
    glActiveTexture(GL_TEXTURE0 + idx);
    glBindTexture(GL_TEXTURE_2D, *tNormal);
    glUniform1i(lNormal, idx);
    glUniform1i(lUseNormalTexture, 1);
  } else {
    glUniform1i(lUseNormalTexture, 0);
  }

  // AO / Roughness / Metallic
  if (tARM) {
    int idx = 2;
    glActiveTexture(GL_TEXTURE0 + idx);
    glBindTexture(GL_TEXTURE_2D, *tARM);
    glUniform1i(lARM, idx);
    glUniform1i(lUseARMTexture, 1);
  } else {
    glUniform1i(lUseARMTexture, 0);
  }

  // Emission
  if (tEmission) {
    int idx = 3;
    glActiveTexture(GL_TEXTURE0 + idx);
    glBindTexture(GL_TEXTURE_2D, *tEmission);
    glUniform1i(lEmission, idx);
    glUniform1i(lUseEmissionTexture, 1);
  } else {
    glUniform1i(lUseEmissionTexture, 0);
  }
}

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

  lDiffuse = glGetUniformLocation(program, "tDiffuse");
  lNormal = glGetUniformLocation(program, "tNormal");
  lARM = glGetUniformLocation(program, "tARM");
  lEmission = glGetUniformLocation(program, "tEmission");

  lUseDiffuseTexure = glGetUniformLocation(program, "useDiffuseTexture");
  lUseNormalTexture = glGetUniformLocation(program, "useNormalTexture");
  lUseARMTexture = glGetUniformLocation(program, "useARMTexture");
  lUseEmissionTexture = glGetUniformLocation(program, "useEmissionTexture");
}

}  // namespace model_viewer
