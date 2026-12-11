// =============================================================================
// Instance__AppUnit404Templates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__AppUnit404Templates.cpp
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

#include "v8datamodel/DebugSettings.h"
#include "v8tree/Instance.h"
#include "util/Object.h"

namespace RBX
{
	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing)
		{
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}
}

template RBX::DebugSettings& RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton();

template std::map<const RBX::Name*, const RBX::ICreator*>& RBX::AbstractFactoryProduct<RBX::Instance>::getCreators();
