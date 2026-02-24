#pragma once
#include <imgui/imgui.h>

#include <functional>
#include <memory>
#include <optional>
#include <queue>
#include <string>

#include "camera.h"
#include "gl.h"
#include "render_preview.h"

class Camera;

namespace ui::colors {

inline const ImVec4 SHADE_2 = ImColor(56, 85, 85, 255);
inline const ImVec4 SHADE_3 = ImColor(48, 66, 66, 255);
inline const ImVec4 SHADE_4 = ImColor(32, 58, 58, 255);
inline const ImVec4 SHADE_5 = ImColor(24, 39, 39, 255);
inline const ImVec4 SHADE_6 = ImColor(16, 38, 39, 255);
inline const ImVec4 SHADE_7 = ImColor(8, 27, 28, 255);
inline const ImVec4 SHADE_8 = ImColor(6, 20, 21, 255);
inline const ImVec4 SHADE_9 = ImColor(4, 13, 14, 255);

}  // namespace ui::colors

namespace ui {

// clang-format off
inline const ImVec2   INSET              = {0, 0};
inline const ImVec2   LAYOUT_INSET       = {8, 8};
inline const int      LINE_HEIGHT        = 13;
inline const int      INNER_GAP          = 8;
inline const int      ROUNDING           = 8;
inline const ImVec2   MENU_BAR_PADDING   = {12, 12};
inline const float    MENU_BAR_HEIGHT    = LINE_HEIGHT + MENU_BAR_PADDING.y * 2;
inline const ImVec2   MAIN_MARGIN        = {8, 0};
inline const ImVec2   SIDE_PANEL_PADDING = {12, 12};
inline const int      SIDE_PANEL_WIDTH   = 320;
inline const ImVec2   STATUS_BAR_PADDING = {16, 8};
inline const int      STATUS_BAR_HEIGHT  = LINE_HEIGHT + STATUS_BAR_PADDING.y * 2;
inline const ImVec2   FRAME_PADDING      = {8, 4};

inline const ImVec4   BG_COLOR           = colors::SHADE_7;
inline const ImVec4   TEXT_COLOR         = ImColor(181, 183, 188, 255);
inline const ImVec4   GAP_COLOR          = BG_COLOR;
inline const ImVec4   PANEL_BG_COLOR     = colors::SHADE_5;
inline const ImVec4   STATUS_BAR_COLOR   = BG_COLOR;

inline const ImVec4   MENU_HOVERED       = colors::SHADE_5;
inline const ImVec4   MENU_SELECTED      = colors::SHADE_3;
inline const ImVec4   ITEM_NORMAL        = colors::SHADE_6;
inline const ImVec4   ITEM_HOVERED       = colors::SHADE_4;
inline const ImVec4   ITEM_ACTIVE        = colors::SHADE_2;

inline const float    STATUS_DURATION    = 3;

inline const float    SLIDER_SPEED_INT   = 0.1f;
inline const float    SLIDER_SPEED_FLOAT = 0.005f;
// clang-format on

class UI {
 public:
  int wW, wH;  // window
  int vW, vH;  // viewport
  GLFWwindow* window;
  std::shared_ptr<GLFWwindow> renderWindow;

  bool showOverlays = true;
  bool isViewportFocused = false;
  bool isViewportMaximized = false;
  bool shouldFocusViewport = true;

  std::optional<std::string> errorLog;

  GLuint* viewportTextureID;

  overlay::RenderPreview renderPreview;

  bool InitUI(const int width, const int height, const char* title);
  void Terminate();
  bool NewFrame();
  void Startup();
  void Render();

  void InitRenderWindow();
  void DestroyRenderWindow();

  void MaximizeViewport(bool set);
  void SetCamera(Camera& camera) { this->camera = &camera; }

  void UpdateCameraControl();
  void UpdateStatus(const std::string message);
  void QueueDeferredTask(std::function<void()> task);
  void Quit();
  void OnWindowResize(int width, int height);
  void RenderSidePanel();

 private:
  Camera* camera;
  std::string statusMessage;
  float statusClearTime;
  std::queue<std::function<void()>> deferredTasks;

  void HandleDeferredTask();
  void HandleFocusViewport();

  void PopGlobalStyles();
  void PushGlobalStyles();
  void RenderMain();
  void RenderMainMenu();
  void RenderStatusBar();
  void RenderViewport();

  // Shortcuts
  static void OnKeyPressed(GLFWwindow* window, int key, int scancode,
                           int action, int mods);
  void ToggleTimelinePlay();
  void ToggleCameraMode();
};

ImVec2 CalculateWindowSize(ImVec2 viewport);

GLFWwindow* InitWindow(const int width, const int height, const char* title);

std::shared_ptr<GLFWwindow> InitInvisibleWindow(GLFWwindow* share);

bool MakeContextCurrent(GLFWwindow* window);

}  // namespace ui