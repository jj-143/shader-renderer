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
#include "texture.h"

const auto DEFAULT_VERT = (global::SHADER_ROOT / "material.vert").string();
const auto DEFAULT_FRAG = (global::SHADER_ROOT / "material.frag").string();

namespace {

using namespace node;
using namespace model_viewer;

// TODO: InputBuilder
Input MakeModelInput() {
  auto input = Input(InputType::File, "Model", true);
  input.label = "Model (FBX/GLTF)";
  return input;
}

const auto Spec = NodeInfo{
    .name = "example.model_viewer",
    .label = "Model Viewer",
    .inputs =
        {
            MakeModelInput(),
            Input(InputType::File, "Vertex Shader", DEFAULT_VERT, true),
            Input(InputType::File, "Fragment Shader", DEFAULT_FRAG, true),
            Input(InputType::File, "Diffuse"),
            Input(InputType::File, "Normal"),
            Input(InputType::File, "AO/Rough/Metal"),
            Input(InputType::File, "Emission"),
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

    GetInput("Vertex Shader")->OnUpdateFn =
        GetInput("Fragment Shader")->OnUpdateFn =
            [this](auto) { material.reset(); };

    GetInput("Diffuse")->OnUpdateFn = [&](auto) { tDiffuse.reset(); };
    GetInput("Normal")->OnUpdateFn = [&](auto) { tNormal.reset(); };
    GetInput("AO/Rough/Metal")->OnUpdateFn = [&](auto) { tARM.reset(); };
    GetInput("Emission")->OnUpdateFn = [&](auto) { tEmission.reset(); };
  }

  void Validate(renderer::Context& ctx) override {
    ValidateModel();
    ValidateMaterial();
    ValidateDiffuse();
    ValidateNormal();
    ValidateARM();
    ValidateEmission();
    RenderSceneNodeInternal::Validate(ctx);
  }

 private:
  std::shared_ptr<SceneObject> object;
  std::shared_ptr<Material> material;
  std::shared_ptr<Texture> tDiffuse;
  std::shared_ptr<Texture> tNormal;
  std::shared_ptr<Texture> tARM;
  std::shared_ptr<Texture> tEmission;

  void ValidateModel() {
    if (object) return;

    const auto& path = GetInput("Model")->Value<std::string>();

    if (path.empty()) return;

    scene.objects.clear();

    if (object = ImportModel(path); !object) return;

    object->material = material;

    scene.objects.push_back(object);

    // Make sure to validate the Mesh
    MarkForValidation();
  }

  void ValidateMaterial() {
    if (material) return;

    auto vertInput = GetInput("Vertex Shader");
    auto fragInput = GetInput("Fragment Shader");

    const auto& vertPath = vertInput->Value<std::string>();
    const auto& fragPath = fragInput->Value<std::string>();

    if (vertPath.empty() || fragPath.empty()) return;

    material = std::make_shared<Material>(vertPath, fragPath);
    material->tDiffuse = tDiffuse;
    material->tNormal = tNormal;
    material->tARM = tARM;
    material->tEmission = tEmission;

    if (object) {
      object->material = material;
    }

    MarkForValidation();
  }

  void ValidateDiffuse() {
    if (tDiffuse) return;

    auto path = GetInput("Diffuse")->Value<std::string>();

    if (path.empty()) return;

    tDiffuse = std::make_shared<Texture>(path);
    LoadTexture(*tDiffuse);

    if (material) {
      material->tDiffuse = tDiffuse;
    }
  }

  void ValidateNormal() {
    if (tNormal) return;

    auto path = GetInput("Normal")->Value<std::string>();

    if (path.empty()) return;

    tNormal = std::make_shared<Texture>(path);
    LoadTexture(*tNormal, GL_RGBA);

    if (material) {
      material->tNormal = tNormal;
    }
  }

  void ValidateARM() {
    if (tARM) return;

    auto path = GetInput("AO/Rough/Metal")->Value<std::string>();

    if (path.empty()) return;

    tARM = std::make_shared<Texture>(path);
    LoadTexture(*tARM, GL_RGBA);

    if (material) {
      material->tARM = tARM;
    }
  }

  void ValidateEmission() {
    if (tEmission) return;

    auto path = GetInput("Emission")->Value<std::string>();

    if (path.empty()) return;

    tEmission = std::make_shared<Texture>(path);
    LoadTexture(*tEmission);

    if (material) {
      material->tEmission = tEmission;
    }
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
