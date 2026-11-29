// =============================================================================
// mainfrm__CDataModelPropGridUpdate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/mainfrm__CDataModelPropGridUpdate.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CDataModelPropGrid.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"

void CDataModelPropGrid::update(boost::shared_ptr<RBX::DataModel> model,
                              boost::shared_ptr<RBX::DataModel>)
{
    if (dataModel) {
        RBX::DataModel::Lock lock(dataModel);
        setSelection(NULL);
    }
    dataModel = model.get();
    if (dataModel) {
        RBX::DataModel::Lock lock(dataModel);
        setSelection(RBX::ServiceProvider::create<RBX::Selection>(dataModel));
    }
}
