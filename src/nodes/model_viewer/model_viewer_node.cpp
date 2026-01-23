#include <memory>
#include <string>

#include "global.h"
#include "import_model.h"
#include "material.h"
#include "node_input.h"
#include "node_registry.h"
#include "render_scene_node_internal.h"
#include "scene.h"
#include "scene_object.h"
#include "shader_node.h"

const auto DEFAULT_VERT = (global::SHADER_ROOT / "material.vert").string();
const auto DEFAULT_FRAG = (global::SHADER_ROOT / "material.frag").string();

namespace {

using namespace node;
using namespace model_viewer;

const auto Spec = NodeInfo{
    .name = "example.model_viewer",
    .label = "Model Viewer",
    .inputs =
        {
            Input(InputType::File, "Model", true),
        },
    .uniforms = {},
};

}  // namespace

namespace node {

class ModelViewerNode : public RenderSceneNodeInternal {
 public:
  ModelViewerNode() : RenderSceneNodeInternal(Spec.name) {}

  std::shared_ptr<ShaderNode> Clone() override {
    return std::make_shared<ModelViewerNode>(*this);
  }

  void Init() override {
    RenderSceneNodeInternal::Init();

    GetInput("Model")->OnUpdateFn = [this](auto) { object.reset(); };
  }

  void Validate(renderer::Context& ctx) override {
    ValidateModel();
    RenderSceneNodeInternal::Validate(ctx);
  }

 private:
  std::shared_ptr<SceneObject> object;

  void ValidateModel() {
    if (object) return;

    const auto& path = GetInput("Model")->Value<std::string>();

    if (path.empty()) return;

    scene.objects.clear();

    if (object = ImportModel(path); !object) return;

    object->material = std::make_shared<Material>(DEFAULT_VERT, DEFAULT_FRAG);

    scene.objects.push_back(object);

    // Make sure to validate the Mesh
    MarkForValidation();
  }
};

}  // namespace node

namespace node::registry {

void RegisterModelViewerNode() {
  NodeEntry entry{
      .spec = Spec,
      .Create = [] { return std::make_shared<ModelViewerNode>(); },
  };
  RegisterNode(entry);
}

}  // namespace node::registry
