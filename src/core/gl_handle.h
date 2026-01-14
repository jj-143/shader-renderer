#pragma once

#include <format>
#include <string>
#include <utility>

#include "gl.h"

/**
 * OpenGL resource handle.
 * Manages acquiring and releasing the resource.
 */
template <typename HandleTrait>
class GLHandle {
 public:
  GLHandle() = default;

  GLHandle(const GLHandle&) = delete;
  GLHandle& operator=(const GLHandle&) = delete;

  GLHandle(GLHandle&& other) noexcept { id = std::exchange(other.id, 0); }

  GLHandle& operator=(GLHandle&& other) noexcept {
    if (this != &other) {
      Destroy();
      id = std::exchange(other.id, 0);
    }
    return *this;
  }

  ~GLHandle() { Destroy(); }

  operator GLuint() const { return id; }

  GLuint Get() const { return id; }

  bool Initialized() const { return id != 0; }

  void Init() {
    if (Initialized()) Destroy();
    HandleTrait::Create(id);
  }

  void Destroy() {
    if (!Initialized()) return;
    HandleTrait::Destroy(id);
    id = 0;
  }

 private:
  GLuint id = 0;
};

template <typename T>
struct std::formatter<GLHandle<T>> : std::formatter<GLuint> {
  auto format(const GLHandle<T>& handle, std::format_context& ctx) const {
    return std::formatter<GLuint>::format(handle.Get(), ctx);
  }
};

struct BufferTrait {
  static void Create(GLuint& id);
  static void Destroy(GLuint id);
};

struct FramebufferTrait {
  static void Create(GLuint& id);
  static void Destroy(GLuint id);
};

struct TextureTrait {
  static void Create(GLuint& id);
  static void Destroy(GLuint id);
};

struct VAOTrait {
  static void Create(GLuint& id);
  static void Destroy(GLuint id);
};

using BufferHandle = GLHandle<BufferTrait>;
using FramebufferHandle = GLHandle<FramebufferTrait>;
using TextureHandle = GLHandle<TextureTrait>;
using VAOHandle = GLHandle<VAOTrait>;

/// An id for each VAO structure, for sharing VAOs
using VAOID = int;
