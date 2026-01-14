#pragma once

#include <memory>
#include <string>

#include "gl.h"
#include "gl_handle.h"
#include "scene.h"
#include "scene_renderer.h"
#include "shader_node.h"

namespace node {

using namespace model_viewer;

/**
 * A Node renders its `Scene`
 *
 * ---
 * This is basically just a FragShaderNode with Scene and SceneRenderer
 */
class RenderSceneNodeInternal : public ShaderNode {
 public:
  RenderSceneNodeInternal(const std::string& name = "RenderSceneNodeInternal")
      : ShaderNode(name) {}

  std::shared_ptr<ShaderNode> Clone() override {
    return std::make_shared<RenderSceneNodeInternal>(*this);
  }

  void Init() override {
    colorbuffer = std::make_shared<TextureHandle>();
    depthStencilbuffer = std::make_shared<TextureHandle>();
    framebuffer = std::make_shared<FramebufferHandle>();

    colorbuffer->Init();
    depthStencilbuffer->Init();
    framebuffer->Init();

    // Colorbuffer
    glBindTexture(GL_TEXTURE_2D, *colorbuffer);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Depth & Stencil
    glBindTexture(GL_TEXTURE_2D, *depthStencilbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, 0, 0, 0,
                 GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, nullptr);

    // FBO
    glBindFramebuffer(GL_FRAMEBUFFER, *framebuffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           *colorbuffer, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                           GL_TEXTURE_2D, *depthStencilbuffer, 0);

    output = *colorbuffer;
  }

  void Execute(renderer::Context& ctx) override {
    if (!isValid) return;

    glBindFramebuffer(GL_FRAMEBUFFER, *framebuffer);
    glBindImageTexture(0, *colorbuffer, 0, GL_FALSE, 0, GL_WRITE_ONLY,
                       GL_RGBA16F);
    glViewport(0, 0, width, height);

    renderer.Render(ctx, scene);
  }

  void SetSize(int width, int height) override {
    this->width = width;
    this->height = height;
    glBindTexture(GL_TEXTURE_2D, *colorbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA,
                 GL_FLOAT, NULL);

    glBindTexture(GL_TEXTURE_2D, *depthStencilbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, width, height, 0,
                 GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, nullptr);
  }

  void Validate(renderer::Context& ctx) override {
    renderer.ValidateScene(ctx, scene);

    isValid = renderer.isValid;

    if (isValid) {
      RegisterShaders(GetShaders(scene));
    }
  }

 protected:
  Scene scene;

 private:
  std::shared_ptr<FramebufferHandle> framebuffer;
  std::shared_ptr<TextureHandle> colorbuffer;
  std::shared_ptr<TextureHandle> depthStencilbuffer;

  /// The actual render is delegated, so also pass the Node's uniform
  SceneRenderer renderer{uniforms};
};

}  // namespace node
