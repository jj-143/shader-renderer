#include "node_entries.h"

namespace node::registry {

void RegisterAllNodes() {
  RegisterLinearToSRGBNode();
  RegisterModelViewerNode();
  RegisterComputeShaderNode();
  RegisterFragShaderNode();
}

}  // namespace node::registry
