// =============================================================================
// CWorkspaceSelection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CWorkspaceSelection.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include <algorithm>
#include <boost/bind.hpp>
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "v8xml/SerializerV2.h"

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance);

std::auto_ptr<XmlElement> CWorkspace::writeXmlSelection() {
    std::auto_ptr<XmlElement> result(SerializerV2::newRootElement());
    RBX::DataModel::Lock lock(dataModel);
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(dataModel ? dataModel->getWorkspace() : 0);
    std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(&collectSelection, result.get(), _1));
    return result;
}

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance) {
    if (XmlElement* node = instance->write())
        root->addChild(node);
}
