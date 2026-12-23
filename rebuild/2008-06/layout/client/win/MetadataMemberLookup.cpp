// =============================================================================
// MetadataMemberLookup.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MetadataMemberLookup.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include "reflection/function.h"
#include "reflection/signal.h"

namespace RBX { namespace Reflection { namespace Metadata {

		// The null check inside the helper is what keeps the caller's own test from being threaded.
		static __forceinline Instance* childOf(Instance* parent, const std::string& name)
		{
			if (parent)
				return parent->findFirstChildByName(name);
			return NULL;
		}

		RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
		{
			Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
			if (item) {
				RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
				if (members) return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
			}
			return NULL;
		}

		RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::FunctionDescriptor& descriptor) const
		{
			Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
			if (item) {
				RBX::Reflection::Metadata::Functions* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>();
				if (members) return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
			}
			return NULL;
		}

		RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::SignalDescriptor& descriptor) const
		{
			Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
			if (item) {
				RBX::Reflection::Metadata::Events* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Events>();
				if (members) return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
			}
			return NULL;
		}

}}}
