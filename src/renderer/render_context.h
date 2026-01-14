#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "camera.h"
#include "gl.h"
#include "gl_handle.h"
#include "node_input.h"

class ShaderManager;
struct Shader;

namespace node {
class Node;
}  // namespace node

namespace model_viewer {
class SceneRenderer;
}

namespace renderer {

class Compositor;

struct Context {
  std::shared_ptr<Compositor> compositor;
  ShaderManager& shaderManager;
  Camera* camera;

  bool rendered = false;
  bool forceRender = false;

  std::unordered_map<std::string, node::Input> uniforms = {
      {"iTime", node::Input{node::InputType::Float, "iTime"}},
      {"view", node::Input{node::InputType::Mat4, "view"}},
      {"projection", node::Input{node::InputType::Mat4, "projection"}},
  };

  Context(std::shared_ptr<Compositor> c, ShaderManager& s, Camera* cam)
      : compositor(c), shaderManager(s), camera(cam) {}

  std::pair<GLuint, bool> GetOrCreateVAO(VAOID vaoID);

  friend class node::Node;                   // UseShader
  friend class model_viewer::SceneRenderer;  // UseShader

 private:
  std::unordered_map<VAOID, VAOHandle> VAOs;

  void UseShader(Shader& shader, std::vector<node::Input>& uniforms);
};

}  // namespace renderer
