#include "scene.h"

#include <memory>
#include <vector>

#include "material.h"
#include "scene_object.h"

struct Shader;

namespace model_viewer {

std::vector<std::shared_ptr<Shader>> GetShaders(const Scene& scene) {
  std::vector<std::shared_ptr<Shader>> result;

  for (const auto& object : scene.objects) {
    const auto& material = object->material;

    if (!material || !material->shader) continue;

    result.push_back(material->shader);
  }

  return result;
}

}  // namespace model_viewer
