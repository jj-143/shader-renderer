#include "shader_manager.h"

#include <filesystem>

#include "global.h"
#include "logger.h"
#include "shader_loader.h"

namespace {

struct ShaderDeleter {
  std::weak_ptr<ShaderManager> weakManager;
  ShaderDeleter(std::weak_ptr<ShaderManager> manager) : weakManager(manager) {}

  void operator()(Shader* sp) {
    if (auto manager = weakManager.lock()) {
      manager->DeleteShader(*sp);
    }
    delete sp;
  }
};

void CompileShader(Shader& shader) {
  shader.isDirty = false;

  ShaderCompileResult result;

  switch (shader.type) {
    case ShaderType::ComputeShader:
      result = MakeComputeShader(shader.path);
      break;
    case ShaderType::VertFragShader:
      result = MakeVertFragShader(shader.vertPath, shader.path);
      break;
    default:
      result = {
          .isSuccess = false,
          .program = 0,
          .error = "Not Implemented ShaderType",
      };
      break;
  }

  if (!result.isSuccess) {
    shader.isValid = false;
    shader.error = error::Error{
        .label = shader.path,
        .log = result.error,
    };
    return;
  }

  shader.isValid = true;
  shader.program = result.program;
}

}  // namespace

std::shared_ptr<ShaderManager> ShaderManager::Create() {
  return std::shared_ptr<ShaderManager>(new ShaderManager());
}

void ShaderManager::DeleteShader(Shader& sp) {
  watcherMap.erase(sp.id);
  cache.erase(sp.id);
  DeleteProgram(sp.program);
}

bool ShaderManager::HasCompileErrors() { return compileErrors.size(); }

std::shared_ptr<Shader> ShaderManager::GetComputeShader(
    const std::string& path) {
  if (path.empty()) {
    // TODO: 'empty path' error, although the user should have prevented this.
    return nullptr;
  }

  Key id = path;

  if (auto cached = GetShaderFromCache(id)) return cached;

  if (!std::filesystem::exists(path)) {
    // TODO: 'not exist' Error
    return nullptr;
  }

  auto shader = CreateComputeShader(path);
  RegisterShader(id, shader);

  return shader;
}

std::shared_ptr<Shader> ShaderManager::GetFragShader(const std::string& path) {
  return GetVertFragShader(global::FULL_SCREEN_VERT.path, path);
}

std::shared_ptr<Shader> ShaderManager::GetVertFragShader(
    const std::string& vertPath, const std::string& fragPath) {
  if (vertPath.empty() || fragPath.empty()) {
    // TODO: 'empty path' error, although the user should have prevented this.
    return nullptr;
  }

  Key id = std::format("{}_{}", vertPath, fragPath);

  if (auto cached = GetShaderFromCache(id)) return cached;

  if (!std::filesystem::exists(vertPath)) {
    // TODO: 'not exist' Error
    return nullptr;
  }

  if (!std::filesystem::exists(fragPath)) {
    // TODO: 'not exist' Error
    return nullptr;
  }

  auto shader = CreateVertFragShader(vertPath, fragPath);
  RegisterShader(id, shader);

  return shader;
}

void ShaderManager::Refresh(std::vector<error::Error>& reports) {
  compileErrors.clear();

  std::erase_if(cache, [](auto& item) { return item.second.expired(); });

  for (auto& [key, shaderCache] : cache) {
    if (auto shader = shaderCache.lock()) {
      if (shader->isDirty) {
        CompileShader(*shader);
      };

      if (!shader->isValid && shader->error) {
        compileErrors.emplace_back(shader->error.value());
      }
    }
  }

  reports.insert(reports.end(), compileErrors.begin(), compileErrors.end());

  needRefresh = false;
}

std::shared_ptr<Shader> ShaderManager::CreateComputeShader(
    const std::string& path) {
  std::shared_ptr<Shader> shader(new Shader(), ShaderDeleter{weak_from_this()});
  shader->type = ShaderType::ComputeShader;
  shader->path = path;
  return shader;
}

std::shared_ptr<Shader> ShaderManager::CreateVertFragShader(
    const std::string& vertPath, const std::string& fragPath) {
  std::shared_ptr<Shader> shader(new Shader(), ShaderDeleter{weak_from_this()});
  shader->type = ShaderType::VertFragShader;
  shader->path = fragPath;
  shader->vertPath = vertPath;
  return shader;
}

std::shared_ptr<Shader> ShaderManager::GetShaderFromCache(const Key& path) {
  if (cache.contains(path)) return cache[path].lock();
  return nullptr;
}

void ShaderManager::RegisterShader(const std::string& id,
                                   std::shared_ptr<Shader> shader) {
  shader->id = id;
  shader->isDirty = true;
  Watch(*shader);
  cache[id] = shader;
  needRefresh = true;
}

void ShaderManager::Watch(Shader& shader) {
  /**
   * Debounce needed for modified event firing 2 times.
   * see: https://github.com/ThomasMonkman/filewatch/issues/27
   * They said it's Windows API related, but it happens on Linux too.
   */

  shader.lastModified = glfwGetTime();

  auto callback = [this, &shader]([[maybe_unused]] const std::string& path,
                                  const filewatch::Event changeType) {
    if (changeType != filewatch::Event::modified) return;
    float now = glfwGetTime();
    if (now - shader.lastModified < .1f) return;

    needRefresh = true;
    shader.isDirty = true;
    shader.lastModified = now;
  };

  auto& watchers = watcherMap[shader.id];

  watchers.push_back(std::make_unique<FileWatch>(shader.path, callback));

  if (!shader.vertPath.empty()) {
    watchers.push_back(std::make_unique<FileWatch>(shader.vertPath, callback));
  }
}
