#pragma once

#include <memory>
#include <string>
#include <vector>

namespace model_viewer {

class Mesh;

std::vector<std::shared_ptr<Mesh>> ImportMesh(const std::string& path);

}  // namespace model_viewer
