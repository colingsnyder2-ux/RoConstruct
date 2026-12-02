// =============================================================================
// Clump.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Clump.cpp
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

// INFERRED: RBX::Clump::sub_005e6240 (placeholder name for 005e6240 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"

void RBX::Clump::sub_005e6240(Assembly* value)
{
	assembly = value;
	for (unsigned int i = 0; i < children.size(); ++i)
	{
		children[i]->sub_005e6240(value);
	}
}

// INFERRED: RBX::Clump::sub_005e6ba0 (placeholder name for 005e6ba0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_CLUMP_DECL

#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"

void RBX::Clump::sub_005e6ba0(G3D::Array<const void*>& edges)
{
	RBX::EdgeIterator it = RBX::EdgeIterator::begin(rootPrimitive);
	static RBX::EdgeIterator stop;
	RBX::EdgeIterator finish = stop;
	while (it != finish)
	{
		edges.append(*it);
		++it;
	}
}

namespace RBX {
void Clump::removePrimitiveImp(RBX::Primitive* p)
{
	RBX::Primitive* child = RBX::PrimIterator::findFirstChild(p, RBX::PrimIterator::IN_CLUMP);
	while (child) {
		removePrimitiveImp(child);
		onPrimitivesChanged();
		child = RBX::PrimIterator::findFirstChild(p, RBX::PrimIterator::IN_CLUMP);
	}
	p->getBody()->setParent(NULL);
	p->setClump(NULL);
}
}
