#include "v8datamodel/ChangeHistoryService.h"
// =============================================================================
// ChangeHistoryFactory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistoryFactory.cpp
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

namespace RBX { extern char sChangeHistoryService[]; }
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

namespace RBX
{
	template<> Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,
		FactoryProduct<ChangeHistoryService, Instance, sChangeHistoryService> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), RBX::sChangeHistoryService);
		return descriptor;
	}
	// The DescribedCreatable(Arg0Type) template body is defined inline in reflection/reflection.h.
	template DescribedCreatable<ChangeHistoryService,Instance,sChangeHistoryService>::DescribedCreatable(const char*);
}
