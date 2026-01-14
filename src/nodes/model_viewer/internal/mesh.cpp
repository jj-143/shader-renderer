#include "mesh.h"

#include "gl.h"
#include "gl_handle.h"

namespace model_viewer {

void Mesh::Init() {
  vbo = std::make_shared<BufferHandle>();
  ebo = std::make_shared<BufferHandle>();

  vbo->Init();
  ebo->Init();
}

void Mesh::BindData() const {
  glBindBuffer(GL_ARRAY_BUFFER, *vbo);

  glBufferData(GL_ARRAY_BUFFER, vertices.size() * (sizeof(Vertex)),
               &vertices[0], GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(VertexIndex),
               &indices[0], GL_STATIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Mesh::Draw(GLuint VAO) const {
  glBindVertexArray(VAO);

  glBindVertexBuffer(0, *vbo, 0, sizeof(Vertex));
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *ebo);

  glDrawElements(GL_TRIANGLES, indices.size(), VertexIndexSize, 0);

  glBindVertexArray(0);
}

void Mesh::FormatVAO(GLuint VAO) const {
  glBindVertexArray(VAO);

  // aPosition
  glEnableVertexAttribArray(0);
  glVertexAttribFormat(0, 3, GL_FLOAT, GL_FALSE, 0);
  glVertexAttribBinding(0, 0);

  // aNormal
  glEnableVertexAttribArray(1);
  glVertexAttribFormat(1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
  glVertexAttribBinding(1, 0);

  // aTangent
  glEnableVertexAttribArray(2);
  glVertexAttribFormat(2, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, tangent));
  glVertexAttribBinding(2, 0);

  // aUV
  glEnableVertexAttribArray(3);
  glVertexAttribFormat(3, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, uv));
  glVertexAttribBinding(3, 0);

  glBindVertexArray(0);
}

}  // namespace model_viewer
