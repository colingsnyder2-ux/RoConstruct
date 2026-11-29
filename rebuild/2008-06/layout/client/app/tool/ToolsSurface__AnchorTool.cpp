// =============================================================================
// ToolsSurface__AnchorTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__AnchorTool.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "tool/ModelTools.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"
#include "util/Sound.h"

namespace RBX
{
Instance* findUnanchoredPart(Instance* instance)
{
    if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
        if (!part->getAnchored()) return part;
    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > children = instance->children.read();
    if (children) {
        std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
        std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin();
        for (; it != end; ++it)
            if (findUnanchoredPart(it->get())) return it->get();
    }
    return NULL;
}

void applyAnchored(Instance* instance, const bool& value)
{
    bool local = value;
    if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
        part->setAnchored(local);
    else {
        Instance::AnchorAction action = { local };
        instance->applyAnchoredToChildren(action);
    }
}

void AnchorTool::onMouseHover(const UIEvent& input)
{
    boost::shared_ptr<Instance> previous = target;
    ModelTool::onMouseHover(input);
    if (previous != target) {
        bool value = target ? findUnanchoredPart(target.get()) == NULL : false;
        anchored = value;
    }
}

MouseCommand* AnchorTool::onMouseDown(const UIEvent&)
{
    if (target && !PartInstance::getLocked(target.get())) {
        bool value = findUnanchoredPart(target.get()) != NULL;
        applyAnchored(target.get(), value);
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
    }
    return this;
}
}
