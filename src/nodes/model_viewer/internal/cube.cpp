#include <memory>

#include "mesh.h"
#include "scene_object.h"

namespace {

using namespace model_viewer;

// clang-format off

const glm::vec3 X_UP = {1, 0, 0};
const glm::vec3 Y_UP = {0, 1, 0};
const glm::vec3 Z_UP = {0, 0, 1};

const glm::vec2 T_0 = {0, 0};
const glm::vec2 T_1 = {1, 0};
const glm::vec2 T_2 = {0, 1};
const glm::vec2 T_3 = {1, 1};

const glm::vec3 BTM_0 = {-1, -1, -1};
const glm::vec3 BTM_1 = { 1, -1, -1};
const glm::vec3 BTM_2 = { 1,  1, -1};
const glm::vec3 BTM_3 = {-1,  1, -1};

const glm::vec3 TOP_0 = {-1, -1,  1};
const glm::vec3 TOP_1 = { 1, -1,  1};
const glm::vec3 TOP_2 = { 1,  1,  1};
const glm::vec3 TOP_3 = {-1,  1,  1};

std::vector<Vertex> VERTICES = {
  // Bottom
  {BTM_3, -Z_UP, T_0}, {BTM_2, -Z_UP, T_1},
  {BTM_1, -Z_UP, T_2}, {BTM_0, -Z_UP, T_3}, 

  // Top
  {TOP_0,  Z_UP, T_0}, {TOP_1,  Z_UP, T_1},
  {TOP_2,  Z_UP, T_3}, {TOP_3,  Z_UP, T_2},

  // Left
  {BTM_3, -X_UP, T_0}, {BTM_0, -X_UP, T_1},
  {TOP_0, -X_UP, T_3}, {TOP_3, -X_UP, T_2},

  // RIGHT
  {BTM_1,  X_UP, T_0}, {BTM_2,  X_UP, T_1},
  {TOP_2,  X_UP, T_3}, {TOP_1,  X_UP, T_2},

  // FRONT
  {BTM_0, -Y_UP, T_0}, {BTM_1, -Y_UP, T_1},
  {TOP_1, -Y_UP, T_3}, {TOP_0, -Y_UP, T_2},

  // BACK
  {BTM_2,  Y_UP, T_0}, {BTM_3,  Y_UP, T_1},
  {TOP_3,  Y_UP, T_3}, {TOP_2,  Y_UP, T_2},
};

std::vector<VertexIndex> INDICES = {
  0,1,2,       0,2,3,
  4,5,6,       4,6,7,
  8,9,10,    8,10,11,
  12,13,14, 12,14,15,
  16,17,18, 16,18,19,
  20,21,22, 20,22,23
};

// clang-format on

}  // namespace

namespace model_viewer {

std::shared_ptr<Mesh> Cube() {
  auto mesh = std::make_shared<Mesh>();

  mesh->vertices = VERTICES;
  mesh->indices = INDICES;

  mesh->Init();
  mesh->BindData();

  return mesh;
}

}  // namespace model_viewer
