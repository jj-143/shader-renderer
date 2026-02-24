#include "render_preview.h"

#include <imgui/imgui.h>

#include "gl.h"
#include "gl_handle.h"
#include "ui.h"

namespace {

const char* WINDOW_NAME = "RenderPreview";
const float WINDOW_WIDTH = 300.f;
const float WINDOW_PADDING = 8;

}  // namespace

namespace overlay {

void RenderPreview::Focus() { ImGui::SetWindowFocus(WINDOW_NAME); }

void RenderPreview::Init() {
  texture.Init();

  glBindTexture(GL_TEXTURE_2D, texture);

  // No mipmap
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

void RenderPreview::OpenWindow() { isOpen = true; }

void RenderPreview::Render(const ImVec2& pos) {
  if (!isOpen) return;

  const auto windowHeight = (WINDOW_WIDTH) / width * height +  // image ratio
                            20 +  // default title bar height
                            5;    // needed, don't know why

  /* Window */
  ImVec2 windowSize{WINDOW_WIDTH, windowHeight};

  ImGui::SetNextWindowPos(pos, ImGuiCond_Appearing);
  ImGui::SetNextWindowSize(windowSize, ImGuiCond_Appearing);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
                      {WINDOW_PADDING, WINDOW_PADDING});
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1);

  ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ui::colors::SHADE_8);
  ImGui::PushStyleColor(ImGuiCol_Border, ui::colors::SHADE_5);

  if (!ImGui::Begin(WINDOW_NAME, &isOpen, ImGuiWindowFlags_NoCollapse) ||
      !ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows)) {
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
    ImGui::End();
    isOpen = false;
    return;
  }

  /* PreviewImage */

  // Black background for the image -- for transparency
  ImGui::PushStyleColor(ImGuiCol_ChildBg, {0, 0, 0, 1});

  auto previewSize =
      ImGui::GetWindowSize() -
      ImVec2{WINDOW_PADDING * 2,
             ui::LINE_HEIGHT + 8 + WINDOW_PADDING * 2};  // Menubar + padding

  // Fit by image's ratio
  if (previewSize.x / previewSize.y > width / height) {
    previewSize.x = previewSize.y * width / height;
  } else {
    previewSize.y = previewSize.x * height / width;
  }

  ImGui::BeginChild("PreviewImage", previewSize);

  {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"
    ImGui::Image((ImTextureID)texture.Get(), previewSize, {0, 1}, {1, 0});
#pragma GCC diagnostic pop
  }

  // End PreviewImage
  ImGui::PopStyleColor();
  ImGui::EndChild();

  // End Window
  ImGui::PopStyleColor(2);
  ImGui::PopStyleVar(2);
  ImGui::End();
}

void RenderPreview::SetData(GLubyte* data, int width, int height) {
  this->width = (float)width;
  this->height = (float)height;

  glBindTexture(GL_TEXTURE_2D, texture);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);

  OpenWindow();
}

}  // namespace overlay
