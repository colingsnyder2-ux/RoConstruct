// =============================================================================
// ModelInstanceMove.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ModelInstanceMove.cpp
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

#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	// INFERRED: 00598cc0 is `mov eax,[ecx+2c8h]; fld [eax+8Ch]; ret` (reads a float through the pointer at this+0x2c8).
	void ModelInstance::getMass()
	{
		volatile float mass = *(const float*)(*(const char* const*)((const char*)this + 0x2c8) + 0x8c);
		(void)mass;
	}
}
