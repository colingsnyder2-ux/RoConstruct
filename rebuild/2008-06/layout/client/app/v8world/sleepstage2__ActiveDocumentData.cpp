// =============================================================================
// sleepstage2__ActiveDocumentData.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/sleepstage2__ActiveDocumentData.cpp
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

CRobloxDoc* currentDocument = 0;
CRobloxDoc* activeRobloxDoc = 0;
std::set<ActiveDocView*> activeDocViews;
boost::shared_ptr<RBX::DataModel> activeDocDataModel;

void setCurrentDocument(bool makeCurrent, CRobloxDoc* document) {
    boost::shared_ptr<RBX::DataModel> oldDataModel(activeDocDataModel);
    if (makeCurrent) {
        currentDocument = document;
        activeDocDataModel = document->getDataModel();
    } else {
        if (document == currentDocument)
            currentDocument = 0;
        if (document->getDataModel() == activeDocDataModel)
            activeDocDataModel.reset();
    }
    if (activeDocDataModel != oldDataModel)
        for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
            (*it)->update(activeDocDataModel, oldDataModel);
}

template class std::_Container_base_aux_alloc_real<std::allocator<ActiveDocView *> >;
template class std::allocator<ActiveDocView *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<ActiveDocView *,std::less<ActiveDocView *>,std::allocator<ActiveDocView *>,0> >::_Node *>;
