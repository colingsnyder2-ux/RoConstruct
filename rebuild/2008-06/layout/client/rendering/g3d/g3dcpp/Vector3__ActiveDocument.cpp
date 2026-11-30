// =============================================================================
// Vector3__ActiveDocument.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__ActiveDocument.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ActiveDocView.h"
#include "CRobloxDoc.h"

extern CRobloxDoc* activeRobloxDoc;
void setActiveDocument(bool active, CRobloxDoc* document)
{
    boost::shared_ptr<RBX::DataModel> previous(activeDocDataModel);
    if (active) {
        activeRobloxDoc = document;
        activeDocDataModel = document->getDataModel();
    } else {
        if (document == activeRobloxDoc) activeRobloxDoc = NULL;
        if (document->getDataModel() == activeDocDataModel) activeDocDataModel.reset();
    }
    if (activeDocDataModel != previous) {
        for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
            (*it)->update(activeDocDataModel, previous);
    }
}

template class std::_Tree<std::_Tset_traits<ActiveDocView *,std::less<ActiveDocView *>,std::allocator<ActiveDocView *>,0> >;
