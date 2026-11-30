// =============================================================================
// ViewG3D__ViewRbxGfxDescendant2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ViewG3D__ViewRbxGfxDescendant2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/ViewNew2008.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
namespace RBX { namespace ViewNew {
void ViewRbxGfx::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
{
    if (PartInstance* part=dynamic_cast<PartInstance*>(descendent.get())) {
        new Part(shared_from(part),this);
        return;
    }
    PartInstance* parent=dynamic_cast<PartInstance*>(descendent->getParent());
    if (parent) {
        if (RBX::Texture* texture=dynamic_cast<RBX::Texture*>(descendent.get())) {
            new Texture(texture,parent,this);
            return;
        }
    }
    if (RBX::Decal* decal=dynamic_cast<RBX::Decal*>(descendent.get()))
        new Decal(decal,dynamic_cast<PartInstance*>(decal->getParent()),this);
}
} }

namespace RBX { namespace ViewNew {
void ViewG3D::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
{
    PartInstance* part=dynamic_cast<PartInstance*>(descendent.get());
    if (part) {
        new Part(shared_from(part),this);
    }
    else {
        if (PartInstance* parentPart=dynamic_cast<PartInstance*>(descendent->getParent())) {
            RBX::Texture* texture=dynamic_cast<RBX::Texture*>(descendent.get());
            if (texture) {
                new Texture(texture,parentPart,this);
                return;
            }
        }
        RBX::Decal* decal=dynamic_cast<RBX::Decal*>(descendent.get());
        if (decal) {
            new Decal(decal,dynamic_cast<PartInstance*>(decal->getParent()),this);
            return;
        }
    }
}
} }
