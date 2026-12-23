// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	bool PartInstance::highlightSleepParts = false;  // 00975f8a
	bool PartInstance::highlightAwakeParts = false;  // INFERRED: 00975f8b (next byte), zero
	bool PartInstance::showAnchoredParts = false;    // 00975f8c
	bool PartInstance::showPartCoord = false;        // INFERRED: 00975f8d/8e, zero
	bool PartInstance::showUnalignedParts = false;   // 00975f8e
	bool PartInstance::showSpanningTree = false;     // 00975f8f
	bool Workspace::showWorldCoord = false;          // 00976899
	bool Workspace::showHashGrid = false;            // INFERRED: zero
}
