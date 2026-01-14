#pragma once

#include <vector>

#include "node_input.h"

namespace renderer {
struct Context;
}

namespace model_viewer {

class Scene;

class SceneRenderer {
 public:
  bool isValid;

  SceneRenderer(std::vector<node::Input>& uniforms) : uniforms(uniforms) {}

  void Render(renderer::Context& ctx, const Scene& scene);

  void ValidateScene(renderer::Context& ctx, const Scene& scene);

 private:
  /**
   * This is globally applied uniform while rendering Scene.
   *
   * `RenderSceneNodeInternal` uses `SceneRenderer`, and its "Node uniform"
   * is passed to it, since it delegates actual render to this.
   */
  std::vector<node::Input>& uniforms;
};

}  // namespace model_viewer
