#include "scene_renderer.h"

#include "camera.h"
#include "gl.h"
#include "material.h"
#include "mesh.h"
#include "render_context.h"
#include "scene.h"
#include "scene_object.h"
#include "shader.h"

namespace {
using namespace model_viewer;
void ValidateMeshes(renderer::Context& ctx, const Scene& scene);
bool ValidateMaterials(renderer::Context& ctx, const Scene& scene);
}  // namespace

namespace model_viewer {

void SceneRenderer::Render(renderer::Context& ctx, const Scene& scene) {
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  glClearDepth(1);
  glClearColor(0, 0, 0, 1);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  for (const auto& obj : scene.objects) {
    if (!obj || !obj->material || !obj->GetMesh()) continue;

    const auto& material = obj->material;
    const auto& mesh = obj->GetMesh();

    // Upload Uniforms
    ctx.UseShader(*material->shader, uniforms);

    // Material
    material->UploadTextures();

    material->UploadViewModel(ctx.camera->view * obj->transform.ModelMatrix());
    material->UploadViewNormal(glm::mat3(ctx.camera->view) *
                               obj->transform.NormalMatrix());

    // Material Options
    glCullFace(GL_BACK);

    // Draw
    mesh->Draw(ctx.GetOrCreateVAO(mesh->vaoID).first);
  }
}

void SceneRenderer::ValidateScene(renderer::Context& ctx, const Scene& scene) {
  ValidateMeshes(ctx, scene);
  isValid = ValidateMaterials(ctx, scene);
}

}  // namespace model_viewer

namespace {

using namespace model_viewer;

/// Prepare Meshes -- Create & Format VAO
void ValidateMeshes(renderer::Context& ctx, const Scene& scene) {
  for (const auto& object : scene.objects) {
    const auto& mesh = object->GetMesh();

    if (!mesh) continue;

    const auto [vao, created] = ctx.GetOrCreateVAO(mesh->vaoID);

    if (created) {
      mesh->FormatVAO(vao);
    }
  }
}

/// Prepare Materials -- Compile the Shader
bool ValidateMaterials(renderer::Context& ctx, const Scene& scene) {
  bool allValid = true;

  for (const auto& object : scene.objects) {
    const auto& material = object->material;

    // Just skip if no Material attached
    if (!material) continue;

    material->Validate(ctx);

    allValid &= material->isValid;
  }

  return allValid;
}

}  // namespace
