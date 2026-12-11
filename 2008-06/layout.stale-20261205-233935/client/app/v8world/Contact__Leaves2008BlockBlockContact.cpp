// =============================================================================
// Contact__Leaves2008BlockBlockContact.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Contact__Leaves2008BlockBlockContact.cpp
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

#include "leaves2008/BlockBlockContact2008.h"
#include "v8kernel/Kernel.h"

namespace RBX
{
	BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1)
		: Contact(p0, p1)
	{
		separation = 1e9f;
		feature[0] = -1;
		feature[1] = -1;
		cachedBody = 0;
		cachedAxis = 0;
		separatingAxisId = 0;
		separatingBodyId = 0;
	}

	int BlockBlockContact::numConnectors() const
	{
		return connectors.size();
	}

	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return connectors[i];
	}

	void BlockBlockContact::deleteAllConnectors()
	{
		for (int i = 0; i < connectors.size(); ++i)
		{
			ContactConnector*& c = connectors[i];
			getKernel()->removeConnector(c);
			delete c;
			c = NULL;
		}
		connectors.fastClear();
		matched.fastClear();
	}

	void BlockBlockContact::deleteUnmatchedConnectors()
	{
		for (int i = connectors.size() - 1; i >= 0; i--)
		{
			if (!matched[i] || !connectors[i]->isGeoPairWithinTolerance())
			{
				ContactConnector* connector = connectors[i];
				connectors.fastRemove(i);
				matched.fastRemove(i);
				getKernel()->removeConnector(connector);
				delete connector;
			}
		}
	}
}

namespace RBX
{
void BlockBlockContact::updateConnectors()
{
	if (separation <= 0.0f)
	{
		if (inStage((IStage::StageType)7))
		{
			matched.resize(connectors.size(), false);
			for (int i = 0; i < connectors.size(); ++i)
				matched[i] = false;

			if (planeContact)
				computePlaneContact();
			else
				loadGeoPairEdgeEdge(0, 1, feature[0] - 6, feature[1] - 6);

			deleteUnmatchedConnectors();
		}
	}
	else
	{
		deleteAllConnectors();
		feature[0] = -1;
		feature[1] = -1;
	}
}
}
