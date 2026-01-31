#pragma once

#include <memory>
#include <string>

#include "gl.h"
#include "gl_handle.h"

namespace model_viewer {

class Texture {
 public:
  std::string path;

  /// Loaded texture info. Read-only.
  int width, height, channels;

  Texture(const std::string& path) : path(path) {}

  operator GLuint() const;

  /// Make sure it's ready to load data into it.
  void EnsureBuffer();

 private:
  std::shared_ptr<TextureHandle> handle;
};

void LoadTexture(Texture& tex, GLint internalFormat = GL_SRGB);

}  // namespace model_viewer
