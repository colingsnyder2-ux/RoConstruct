// =============================================================================
// AxisMoveToolBounds.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/unclassified/AxisMoveToolBounds.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "v8datamodel/Selection.h"
#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "util/Extents.h"
#include <algorithm>
namespace RBX
{
void __cdecl collectPart(boost::shared_ptr<Instance> value, std::vector<Primitive*>* parts) { DragUtilities::getPrimitives(value.get(), *parts); }
struct AxisBoundsCallback {
    void (__cdecl* function)(boost::shared_ptr<Instance>, std::vector<Primitive*>*);
    std::vector<Primitive*>* parts;
    AxisBoundsCallback(void (__cdecl* f)(boost::shared_ptr<Instance>, std::vector<Primitive*>*), std::vector<Primitive*>* p) : function(f), parts(p) {}
    void operator()(const boost::shared_ptr<Instance>& p) { function(p, parts); }
};
bool AxisMoveTool::bounds(Extents& out) {
    ServiceClient<Selection> selection(workspace);
    std::vector<Primitive*> parts;
    std::for_each(selection->selection->begin(), selection->selection->end(), AxisBoundsCallback(collectPart, &parts));
    if (parts.size() > 0) { out = Dragger::computeExtents(parts); return true; }
    return false;
}
}
