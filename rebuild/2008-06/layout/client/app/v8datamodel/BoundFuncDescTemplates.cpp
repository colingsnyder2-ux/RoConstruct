// =============================================================================
// BoundFuncDescTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BoundFuncDescTemplates2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Server2008.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Selection.h"

using namespace RBX;
using namespace RBX::Reflection;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class BoundFuncDesc<Network::Server, int(void), 0>;
template class BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1>;
template class BoundFuncDesc<Lighting, float(void), 0>;
template class BoundFuncDesc<Lighting, G3D::Vector3(void), 0>;
template class BoundFuncDesc<PartInstance, float(void), 0>;
template class BoundFuncDesc<ScriptContext, void(double), 1>;
template class BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>;
template class BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0>;
template class BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0>;
template class BoundFuncDesc<Selection, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>;
