#pragma once

#include <memory>
#include <vector>

struct Shader;

namespace model_viewer {

class SceneObject;

class Scene {
 public:
  std::vector<std::shared_ptr<SceneObject>> objects;
};

/**
 * Gather all the Shaders used in the Scene.
 *
 * ---
 * This is currently only for `Node::RegisterShaders()`,
 * and don't really know where it should go.
 *
 * see: TODO in `Node::RegisterShaders()`
 */
std::vector<std::shared_ptr<Shader>> GetShaders(const Scene& scene);

}  // namespace model_viewer
