// =============================================================================
// MetadataClassesRegister.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/MetadataClassesRegister.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "reflection/Metadata.h"
namespace RBX
{
	template<typename C, typename B, const char* N>
	FactoryProduct<C, B, N>::FactoryProduct() {}
	template<typename C, typename B, const char* N>
	DescribedCreatable<C, B, N>::DescribedCreatable() {}
	template<> inline const Name& FactoryProduct<Reflection::Metadata::Class, Reflection::Metadata::Item, Reflection::Metadata::sClass>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sClass>();
	}
	namespace Reflection { namespace Metadata {
			Class::Class() : unknown_150(-1), unknown_154(0) {}
			bool Class::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Members*>(child) != NULL;
			}
}}}
