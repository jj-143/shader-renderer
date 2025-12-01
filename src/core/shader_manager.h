#pragma once

#include <FileWatch/FileWatch.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "error.h"
#include "shader.h"

class ShaderManager : public std::enable_shared_from_this<ShaderManager> {
  using FileWatch = filewatch::FileWatch<std::string>;
  using Key = std::string;

 public:
  bool needRefresh = false;

  static std::shared_ptr<ShaderManager> Create();

  void DeleteShader(Shader& sp);

  bool HasCompileErrors();

  std::shared_ptr<Shader> GetComputeShader(const std::string& path);

  std::shared_ptr<Shader> GetFragShader(const std::string& path);

  std::shared_ptr<Shader> GetVertFragShader(const std::string& vertPath,
                                            const std::string& fragPath);

  void Refresh(std::vector<error::Error>& reports);

 private:
  std::unordered_map<Key, std::weak_ptr<Shader>> cache;
  std::unordered_map<Key, std::vector<std::unique_ptr<FileWatch>>> watcherMap;

  std::vector<error::Error> compileErrors;

  ShaderManager() = default;

  std::shared_ptr<Shader> CreateComputeShader(const std::string& path);

  std::shared_ptr<Shader> CreateVertFragShader(const std::string& vertPath,
                                               const std::string& fragPath);

  std::shared_ptr<Shader> GetShaderFromCache(const Key& path);

  /**
   * Post-creation setup for a new shader created with `Create*Shader()`.
   */
  void RegisterShader(const std::string& id, std::shared_ptr<Shader> shader);

  void Watch(Shader& shader);
};
