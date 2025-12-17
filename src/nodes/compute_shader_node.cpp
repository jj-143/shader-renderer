#include <memory>

#include "gl.h"
#include "gl_handle.h"
#include "node_registry.h"
#include "render_context.h"
#include "shader.h"
#include "shader_manager.h"
#include "shader_node.h"

namespace {

using namespace node;

const auto Spec = NodeInfo{
    .name = "ComputeShaderNode",
    .label = "",
    .inputs = {Input(InputType::File, "Path", true)},
    .uniforms = {},
};

}  // namespace

namespace node {

class ComputeShaderNode : public ShaderNode {
 public:
  ComputeShaderNode() : ShaderNode("ComputeShaderNode") {}

  std::shared_ptr<ShaderNode> Clone() override {
    return std::make_shared<ComputeShaderNode>(*this);
  }

  const NodeInfo& GetSpec() const override { return Spec; }

  void Init() override {
    colorbuffer = std::make_shared<TextureHandle>();
    colorbuffer->Init();

    glBindTexture(GL_TEXTURE_2D, *colorbuffer);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    output = *colorbuffer;
  }

  void Execute(renderer::Context& ctx) override {
    if (!isValid) return;

    glBindImageTexture(0, *colorbuffer, 0, GL_FALSE, 0, GL_WRITE_ONLY,
                       GL_RGBA32F);
    UseShader(ctx, shader);

    // "tDiffuse"
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, input);
    glUniform1i(tDiffuseLocation, 0);

    glDispatchCompute(workgroupCountX, workgroupCountY, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
  }

  void SetSize(int width, int height) override {
    this->width = width;
    this->height = height;
    workgroupCountX = (width + 7) / 8;
    workgroupCountY = (height + 7) / 8;
    glBindTexture(GL_TEXTURE_2D, *colorbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, width, height, 0, GL_RGBA,
                 GL_FLOAT, NULL);
  }

  void Validate(renderer::Context& ctx) override {
    auto& shaderPath = GetInput("Path")->Value<std::string>();

    shader = ctx.shaderManager.GetComputeShader(shaderPath);

    if (!shader) {
      isValid = false;
      return;
    }

    isValid = true;

    tDiffuseLocation = glGetUniformLocation(shader->program, "tDiffuse");

    RegisterShaders({shader});
  }

 private:
  int workgroupCountX = 1;
  int workgroupCountY = 1;

  std::shared_ptr<TextureHandle> colorbuffer;
  std::shared_ptr<Shader> shader;

  GLuint tDiffuseLocation;
};

}  // namespace node

namespace node::registry {

void RegisterComputeShaderNode() {
  NodeEntry entry{
      .spec = Spec,
      .Create = [] { return std::make_shared<ComputeShaderNode>(); },
  };
  RegisterNode(entry);
}

}  // namespace node::registry
