#include "texture.h"

#include <stb/stb_image.h>

#include <string>

namespace model_viewer {

Texture::operator GLuint() const { return handle->Get(); }

void Texture::EnsureBuffer() {
  if (!handle) {
    handle = std::make_shared<TextureHandle>();
  }

  if (!handle->Initialized()) {
    handle->Init();
  }
}

void LoadTexture(Texture& tex, GLint internalFormat) {
  tex.EnsureBuffer();

  unsigned char* data =
      stbi_load(tex.path.c_str(), &tex.width, &tex.height, &tex.channels, 0);

  GLenum dataFormat = tex.channels == 4   ? GL_RGBA
                      : tex.channels == 3 ? GL_RGB
                      : tex.channels == 2 ? GL_RG
                                          : GL_RED;

  glBindTexture(GL_TEXTURE_2D, tex);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, tex.width, tex.height, 0,
               dataFormat, GL_UNSIGNED_BYTE, data);

  glGenerateMipmap(GL_TEXTURE_2D);

  stbi_image_free(data);
}

}  // namespace model_viewer
