#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "gl.h"
#include "gl_handle.h"

namespace model_viewer {

using VertexIndex = unsigned int;
const GLenum VertexIndexSize = GL_UNSIGNED_INT;

struct Vertex {
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec3 tangent;
  glm::vec2 uv;

  Vertex(glm::vec3 pos, glm::vec3 n, glm::vec2 uv)
      : position(pos), normal(n), uv(uv) {}

  Vertex(glm::vec3 pos, glm::vec3 n, glm::vec3 tan, glm::vec2 uv)
      : position(pos), normal(n), tangent(tan), uv(uv) {}
};

class Mesh {
 public:
  /**
   * Use different number for different VAO format.
   *
   * note: Currently there's only 1 type.
   */
  const VAOID vaoID = 1;

  std::vector<Vertex> vertices;
  std::vector<VertexIndex> indices;

  /// Original global tranform
  glm::mat4 transformMatrix{1};

  void Init();

  void BindData() const;

  void Draw(GLuint VAO) const;

  void FormatVAO(GLuint VAO) const;

 private:
  std::shared_ptr<BufferHandle> vbo;
  std::shared_ptr<BufferHandle> ebo;
};

std::shared_ptr<Mesh> Cube();

}  // namespace model_viewer
