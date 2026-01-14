
#include "render_context.h"

#include "gl.h"
#include "gl_handle.h"
#include "node_input.h"
#include "shader.h"

namespace renderer {

void Context::UseShader(Shader& shader, std::vector<node::Input>& uniforms) {
  glUseProgram(shader.program);

  for (auto& uniform : uniforms) {
    UploadUniform(shader, uniform);
  }

  for (auto& [_, uniform] : this->uniforms) {
    UploadUniform(shader, uniform);
  }
}

std::pair<GLuint, bool> Context::GetOrCreateVAO(VAOID vaoID) {
  auto [iter, inserted] = VAOs.try_emplace(vaoID);
  if (inserted) iter->second.Init();
  return {iter->second, inserted};
}

}  // namespace renderer
