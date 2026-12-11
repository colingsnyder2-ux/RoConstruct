// =============================================================================
// Primitive__Exact_PrimitiveEdgeMembership.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Primitive__Exact_PrimitiveEdgeMembership.cpp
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

	void Primitive::removeEdge(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);

		if (e->getEdgeType() == Edge::JOINT)
		{
			p0->joints.removeEdge(e);
			if (p1)
				p1->joints.removeEdge(e);
		}
		else
		{
			p0->contacts.removeEdge(e);
			p1->contacts.removeEdge(e);
		}
		invalidateExternalEdges(p0, p1);
	}

	void Primitive::insertEdge(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);

		if (e->getEdgeType() == Edge::JOINT)
		{
			p0->joints.insertEdge(e);
			if (p1)
				p1->joints.insertEdge(e);
		}
		else
		{
			p0->contacts.insertEdge(e);
			p1->contacts.insertEdge(e);
		}
		invalidateExternalEdges(p0, p1);
	}
}
