/**
 * Linear to sRGB, colorspace converter Node.
 *
 * This is a "preset" for Fragment Shader Node,
 * by setting the `Path` Input in advance.
 */
#include "global.h"
#include "node.h"
#include "node_input.h"
#include "node_registry.h"

namespace node::registry {

void RegisterLinearToSRGBNode() {
  static const NodeInfo Spec{
      .name = "convert.srgb",
      .label = "Linear to sRGB",
      .inputs = {Input(InputType::File, "Path",
                       (global::SHADER_ROOT / "convert-srgb.frag").string(),
                       true)},
      .uniforms = {},
  };

  NodeEntry entry{
      .spec = Spec,
      .Create = [] { return CreateNode("base.fragment"); },
  };
  RegisterNode(entry);
}

}  // namespace node::registry
