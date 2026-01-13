#include "node_registry.h"

#include <unordered_map>

#include "shader_node.h"

namespace {

using namespace node;
using namespace node::registry;

std::unordered_map<std::string, NodeEntry> entries;

/**
 * In case dst is Spec and src is from a project file, the runtime will run with
 * Spec data so input only on the src does nothing
 */
void CopyNodeInfo(NodeInfo& dst, const NodeInfo& src) {
  dst.name = src.name;

  if (!src.label.empty()) {
    dst.label = src.label;
  }

  /**
   * Input:
   *
   * If dst has an input with the same name, restore it by copying only `value`
   * (the only user-editable property).
   * Or, copy those that are persisted on saving.
   *
   * Otherwise, add it as-is.
   */
  for (auto& srcInput : src.inputs) {
    if (auto dstInput = dst.GetInput(srcInput.name)) {
      dstInput->value = srcInput.value;
    } else {
      dst.inputs.emplace_back(srcInput);
    }
  }

  // Uniforms
  for (auto& srcUniform : src.uniforms) {
    if (auto dstUniform = dst.GetUniform(srcUniform.name)) {
      *dstUniform = srcUniform;
    } else {
      dst.uniforms.emplace_back(srcUniform);
    }
  }

  dst.active = src.active;
}

}  // namespace

namespace node::registry {

void RegisterNode(const NodeEntry& entry) { entries[entry.spec.name] = entry; }

std::optional<NodeEntry> GetNodeEntry(const std::string& name) {
  if (entries.contains(name)) {
    return entries[name];
  }
  return std::nullopt;
}

std::vector<NodeEntryListItem> GetNodeList() {
  std::vector<NodeEntryListItem> result;

  for (auto& [_, entry] : entries) {
    result.push_back({
        .name = entry.spec.name,
        .label = entry.spec.label,
    });
  }

  return result;
}

std::shared_ptr<ShaderNode> CreateNode(const std::string& name) {
  auto entry = registry::GetNodeEntry(name);
  if (!entry) return nullptr;

  auto node = (*entry).Create();

  CopyNodeInfo(*node, (*entry).spec);
  return node;
}

std::shared_ptr<ShaderNode> CreateNode(const NodeInfo& info) {
  auto node = CreateNode(info.name);
  if (!node) return nullptr;

  CopyNodeInfo(*node, info);
  return node;
}

}  // namespace node::registry
