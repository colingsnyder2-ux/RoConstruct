// =============================================================================
// TypedPropertyDescriptor_TextureId.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/reflection/TypedPropertyDescriptor_TextureId.cpp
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

#include "reflection/property.h"
#include "reflection/type.h"
#include "util/ContentId.h"
#include "util/TextureId.h"

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: TextureId properties are typed as ContentId (original ctor 005978a0 evaluates singleton<ContentId>()).
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template TypedPropertyDescriptor<TextureId>::TypedPropertyDescriptor(ClassDescriptor&, const char*, const char*,
			std::auto_ptr<TypedPropertyDescriptor<TextureId>::GetSet>, PropertyDescriptor::Functionality);
	}
}
