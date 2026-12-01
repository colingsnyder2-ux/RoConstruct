// =============================================================================
// Exact_BoundFunctionLists.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Exact_BoundFunctionLists.cpp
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

#include <afxwin.h>
#include "reflection/reflection.h"
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "Network/Player.h"
#include "Network/Server2008.h"
#include "Network/Replicator2008.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Lighting2008.h"
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::BoundFuncDesc<DHTMLWindow, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::RunService, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::DataModel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::ChangeHistoryService, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, float(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, double(), 0>;

#include "v8datamodel/Selection.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/Visit.h"
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, boost::shared_ptr<RBX::Reflection::DescribedBase>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, boost::shared_ptr<RBX::Instance>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Soundscape::SoundChannel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Visit, std::string(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, G3D::Vector3(), 0>;

typedef std::vector<boost::shared_ptr<RBX::Instance> > InstanceList;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, boost::shared_ptr<const InstanceList>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Selection, boost::shared_ptr<const InstanceList>(), 0>;
