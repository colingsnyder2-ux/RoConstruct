// =============================================================================
// LogPropertyLine.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/LogPropertyLine.cpp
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

#include "reflection/property.h"
#include "leaves2008/Log2008.h"
#include <G3D/format.h>

// PARKED: 225 B vs 233 B. The target evaluates getStringValue() first, then c_str() of the name, then the category, then the value
// into registers before pushing the format arguments. Rejected: inline args (225 B), named locals in that order (231 B),
// value kept in a named std::string with inline descriptor reads (227 B).
// INFERRED: name (cdecl, ConstProperty by value = descriptor + instance on the stack).
void logProperty(RBX::Reflection::ConstProperty property)
{
	if (property.getDescriptor().hasStringValue())
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information,
			G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.name.c_str(), property.getDescriptor().name.name.c_str(), property.getStringValue().c_str()).c_str());
	}
}
