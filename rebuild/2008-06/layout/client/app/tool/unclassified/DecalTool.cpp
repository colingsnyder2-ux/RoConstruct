// =============================================================================
// DecalTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/unclassified/DecalTool.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "tool/DecalTool.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
void recordCameraHistory(const char*, const Instance*);

MouseCommand* DecalTool::onMouseDown(const UIEvent&)
{
    releaseCapture();
    recordCameraHistory(getName().c_str(), workspace);
    return NULL;
}

void DecalTool::onMouseMove(const UIEvent& event)
{
    PartInstance* part;
    int surfaceId;
    Surface* surface = getSurface(event, part, surfaceId);
    if (part && decal && surface && !part->getPartLocked())
    {
        decal->setParent(part);
        decal->setFace(surface->getNormalId());
    }
    else if (decal)
    {
        decal->setParent(NULL);
    }
}

MouseCommand* DecalTool::onKeyDown(const UIEvent& event)
{
    if (event.key == SDLK_DELETE || event.key == SDLK_ESCAPE)
    {
        releaseCapture();
        if (decal)
            decal->setParent(NULL);
        return NULL;
    }
    return this;
}
}
