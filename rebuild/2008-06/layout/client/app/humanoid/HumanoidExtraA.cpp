// =============================================================================
// HumanoidExtraA.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidExtraA.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "humanoid/Humanoid2008.h"

#include "v8datamodel/PartInstance.h"
#include <string>

// INFERRED: The supplied verified analog is empty. This destructor body follows
// the native class layout, but its byte-exact code generation is unverified.

extern "C" void __fastcall fn_005d7d20(RBX::Humanoid* self, int unusedEdx)
{
	self->RBX::Humanoid::~Humanoid();
}

namespace RBX
{

	inline RBX::Primitive* Humanoid::getTorsoPrimitive() const
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive() : 0;
	}

}

// INFERRED: owner class is unknown; only the Instance* at offset 0x104 matters.
struct Fn5d7a90Owner {
	char pad[0x104];
	RBX::Instance* instance;
};

extern "C" RBX::Instance* __fastcall fn_005d7a90(Fn5d7a90Owner* self, int unusedEdx)
{
	// INFERRED: the original loads the pointer into a register for the null test and
	// reloads it from the member after the string temporary is built. A local copy used
	// only for the test reproduces that load pattern.
	RBX::Instance* p = self->instance;
	return p
		? self->instance->findFirstChildByName(std::string("Right Arm"))
		: 0;
}
