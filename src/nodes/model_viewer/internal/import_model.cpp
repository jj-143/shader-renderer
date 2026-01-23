#include "import_model.h"

#include <memory>
#include <string>
#include <vector>

#include "import_mesh.h"
#include "logger.h"
#include "mesh.h"
#include "scene_object.h"

namespace model_viewer {

std::shared_ptr<SceneObject> ImportModel(const std::string& path) {
  auto meshes = ImportMesh(path);

  if (!meshes.size()) {
    logger::Error("Cannot load model from {}", path);
    return {};
  }

  // Select the first mesh
  auto mesh = meshes[0];

  mesh->Init();
  mesh->BindData();

  auto result = std::make_shared<SceneObject>();
  result->SetMesh(mesh);

  return result;
}

}  // namespace model_viewer
