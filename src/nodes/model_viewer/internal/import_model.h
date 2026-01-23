#pragma once

#include <memory>
#include <string>
#include <vector>

namespace model_viewer {

class SceneObject;

/**
 * Load a model file, make a `SceneObject` with the first `Mesh` in the nodes.
 */
std::shared_ptr<SceneObject> ImportModel(const std::string& path);

}  // namespace model_viewer
