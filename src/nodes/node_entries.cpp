#include "node_entries.h"

namespace node::registry {

void RegisterAllNodes() {
  RegisterTonemappingAgxNode();
  RegisterLinearToSRGBNode();
  RegisterModelViewerNode();
  RegisterComputeShaderNode();
  RegisterFragShaderNode();
}

}  // namespace node::registry
