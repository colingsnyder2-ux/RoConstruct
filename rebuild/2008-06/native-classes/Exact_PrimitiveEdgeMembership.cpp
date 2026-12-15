// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Ownerless investigation ownerless:005e86a0. Real declarations: RBX::Primitive and RBX::EdgeList in
// native-headers/v8world/Primitive2008.h; RBX::Edge in native-headers/AppUnit658/Edge.h.
// 005e86a0 / 005e89f0 carry the Primitive::removeEdge / insertEdge decorated symbols. Their bodies are the
// donor Primitive.cpp statement order with the binary-proved 2008 EdgeList member interface: p0/p1 are read
// before the virtual getEdgeType call; joints use +0x34 with the p1 null check, contacts use +0x18 without it.
#include "v8world/Primitive2008.h"
#include "AppUnit658/Edge.h"

namespace RBX
{
	// INFERRED: Clump::getExternalEdges caches the edge walk at +0x8 and only
	// rebuilds when externalEdgesDirty at +0x14 is set. EdgeList membership
	// changes must invalidate the assemblies containing either primitive.
	static void invalidateExternalEdges(Primitive* p0, Primitive* p1)
	{
		Primitive* primitives[2] = { p0, p1 };
		for (int i = 0; i < 2; ++i)
		{
			Primitive* p = primitives[i];
			if (!p || !p->getClump())
				continue;
			Assembly* assembly = p->getAssemblyNoCheck();
			if (assembly)
				reinterpret_cast<bool*>(reinterpret_cast<char*>(assembly) + 0x14)[0] = true;
		}
	}

	// dedup: RBX::Primitive::removeEdge defined in PrimitiveState.obj


















	// dedup: RBX::Primitive::insertEdge defined in PrimitiveState.obj

















}
