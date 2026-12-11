// =============================================================================
// AutoRecover_006147f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/AutoRecover_006147f0.cpp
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

#include "v8kernel/Body.h"

namespace RBX
{
	void Body::onChildAdded(Body* child)
	{
		// makeCofmDirty() inlined once; only the recursive parent call stays a call.
		// INFERRED: Cofm dirty flag is the byte at +4, SimBody dirty flag is the byte at +8
		// (raw byte offsets, since those members are not visible in the headers).
		if (!cofm || !((char*)cofm)[4])
		{
			if (parent)
				parent->makeCofmDirty();
			else if (simBody)
				((char*)simBody)[8] = 1;
			if (cofm)
				((char*)cofm)[4] = 1;
		}

		// INFERRED: IndexArray::fastAppend stores the index in the child (+0x18) then appends to the G3D::Array.
		children.fastAppend(child);

		if (cofm == NULL)
		{
			cofm = new Cofm(this);
		}
	}
}
