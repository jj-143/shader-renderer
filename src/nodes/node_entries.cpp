#include "node_entries.h"

namespace node::registry {

void RegisterAllNodes() {
  RegisterLinearToSRGBNode();
  RegisterComputeShaderNode();
  RegisterFragShaderNode();
}

}  // namespace node::registry
