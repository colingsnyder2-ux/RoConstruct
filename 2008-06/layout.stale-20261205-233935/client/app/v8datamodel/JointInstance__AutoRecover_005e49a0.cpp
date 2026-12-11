// =============================================================================
// JointInstance__AutoRecover_005e49a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointInstance__AutoRecover_005e49a0.cpp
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

#include "v8datamodel/JointInstance.h"

// INFERRED: allocator (called with 0x120) reached through a fixed-name extern.
extern "C" void* fn_006a0920(int size);

namespace RBX
{
	// INFERRED: Joints2008.h redefines RBX::Joint, so it is not included. GlueJoint is declared
	class GlueJoint
	{
	public:
		GlueJoint();
		static void* operator new(size_t)
		{
			return fn_006a0920(0x120);
		}
		static void operator delete(void*)
		{
		}
	};

	// INFERRED: base ctor (005e4010) is DescribedCreatable<Glue, JointInstance, sGlue>(Joint*).
	Glue::Glue()
		: DescribedCreatable<Glue, JointInstance, sGlue>(reinterpret_cast<Joint*>(new GlueJoint()))
	{
	}
}
