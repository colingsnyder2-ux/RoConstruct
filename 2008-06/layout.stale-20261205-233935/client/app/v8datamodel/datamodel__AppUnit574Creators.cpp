// =============================================================================
// datamodel__AppUnit574Creators.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__AppUnit574Creators.cpp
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

#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "gui/Gui.h"
#include "util/Object.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }

	template size_t ServiceProvider::doGetClassIndex<LocalBackpack>();
	template void ServiceProvider::callDoGetClassIndex<LocalBackpack>();
}

template boost::shared_ptr<RBX::Workspace> RBX::Creatable<RBX::Instance>::create<RBX::Workspace, RBX::DataModel*>(RBX::DataModel*);
template boost::shared_ptr<RBX::GuiRoot> RBX::Creatable<RBX::Instance>::create<RBX::GuiRoot>();
template boost::shared_ptr<RBX::LocalBackpack> RBX::Creatable<RBX::Instance>::create<RBX::LocalBackpack>();

#ifdef DATAMODEL_HEADER_DECLARES_SETUIMESSAGEBRICKCOUNT
#include "reflection/reflection.h"
namespace RBX
{
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_SetUIMessageBrickCount(
		&DataModel::setUiMessageBrickCount,
		"SetMessageBrickCount",
		static_cast<Reflection::FunctionDescriptor::Security>(1));
}
#endif
