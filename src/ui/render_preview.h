#pragma once

#include <imgui/imgui.h>

#include "gl.h"
#include "gl_handle.h"

namespace overlay {

class RenderPreview {
 public:
  TextureHandle texture;

  void Focus();

  void Init();

  void OpenWindow();

  void Render(const ImVec2& pos);

  void SetData(GLubyte* data, int width, int height);

 private:
  float width, height;
  bool isOpen;
};

}  // namespace overlay
