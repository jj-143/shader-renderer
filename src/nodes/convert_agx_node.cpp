/**
 * Tonemapping AgX, colorspace converter Node.
 *
 * This is a "preset" for Fragment Shader Node,
 * by setting the `Path` Input in advance.
 */
#include "global.h"
#include "node.h"
#include "node_input.h"
#include "node_registry.h"

namespace node::registry {

void RegisterTonemappingAgxNode() {
  static const NodeInfo Spec{
      .name = "convert.agx",
      .label = "Tonemapping AgX",
      .inputs = {Input(InputType::File, "Path",
                       (global::SHADER_ROOT / "convert-agx.frag").string(),
                       true)},
      .uniforms = {Input(InputType::Float, "exposure", 1.0f, false)},
  };

  NodeEntry entry{
      .spec = Spec,
      .Create = [] { return CreateNode("base.fragment"); },
  };
  RegisterNode(entry);
}

}  // namespace node::registry
