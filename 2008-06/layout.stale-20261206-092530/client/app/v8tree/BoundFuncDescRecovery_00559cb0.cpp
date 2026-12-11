// =============================================================================
// Instance__BoundFuncDescRecovery_00559cb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__BoundFuncDescRecovery_00559cb0.cpp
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

// // INFERRED: out-of-line definitions declared in reflection/reflection.h (never defined here).
#include "Network/Peer2008.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Selection.h"
#include "util/ContentProvider.h"
#include <boost/shared_ptr.hpp>
#include <string>

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;

		template class BoundFuncDesc<RBX::ServiceProvider, boost::shared_ptr<RBX::Instance>(std::string), 1>;

		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(), 0>;
		template class BoundFuncDesc<RBX::Instance, void(), 0>;

		template class BoundFuncDesc<RBX::Network::Peer, void(bool), 1>;
		template class BoundFuncDesc<RBX::Selection, void(boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >), 1>;
		template class BoundFuncDesc<RBX::DataModel, boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >(RBX::ContentId), 1>;
		template class BoundFuncDesc<RBX::DataModel, void(RBX::ContentId), 1>;
		template class BoundFuncDesc<RBX::DataModel, void(std::string), 1>;
		template class BoundFuncDesc<RBX::ChangeHistoryService, void(bool), 1>;
		template class BoundFuncDesc<RBX::ChangeHistoryService, void(std::string), 1>;
	}
}
