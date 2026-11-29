// =============================================================================
// MouseCommand__OgreAuto_RBX_MouseCommand.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MouseCommand__OgreAuto_RBX_MouseCommand.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/MouseCommand.h"
#include "../../../../../../tools/rbxgs/Client/Rendering/g3d/include/G3D/Ray.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
RBX::Surface* MouseCommand::getSurface(const RBX::UIEvent& uiEvent, RBX::PartInstance*& part, int& surfaceId)
{
	part = getPart(uiEvent, 0);
	if (part) {
		G3D::Ray ray = getUnitMouseRay(uiEvent);
		RBX::Surface* surface = part->getSurface(ray, surfaceId);
		if (surface)
			return surface;
	}
	return 0;
}
}
