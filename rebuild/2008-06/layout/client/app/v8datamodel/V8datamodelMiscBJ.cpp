// =============================================================================
// datamodel__DataModelCtor2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__DataModelCtor2008.cpp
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

// INFERRED: member names/order follow native-headers/v8datamodel/DataModel.h.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "gui/Gui.h"
#include "util/Object.h"

namespace RBX
{
	DataModel::DataModel()
		: VerbContainer(NULL),
		  workspace(Creatable<Instance>::create<Workspace>(this)),
		  guiRoot(Creatable<Instance>::create<GuiRoot>()),
		  guiHooks(Creatable<Instance>::create<GuiRoot>()),
		  guiTarget(NULL),
		  forceArrowCursor(true),
		  drawId(0),   // 0057bb3a stores 0 at +0x250 (drawId; tempMetric is +0x254, see 0057a1fa); 2007 donor DataModel.cpp:715
		  dirty(false),
		  renderEnabled(false),
		  mutex(new boost::recursive_mutex)
	{
		setName("Level");
	}
}

template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
