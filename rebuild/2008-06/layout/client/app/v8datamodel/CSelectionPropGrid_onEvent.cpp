// =============================================================================
// CSelectionPropGrid_onEvent.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CSelectionPropGrid_onEvent.cpp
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

#include "CSelectionPropGrid.h"
#include "v8datamodel/SelectionChanged.h"

IMPLEMENT_DYNAMIC(CSelectionPropGrid, CPropGrid)

CSelectionPropGrid::~CSelectionPropGrid()
{
    setSelection(NULL);
}

void CSelectionPropGrid::onEvent(const RBX::Selection*, RBX::SelectionChanged change)
{
    boost::shared_ptr<RBX::Instance>* p = reinterpret_cast<boost::shared_ptr<RBX::Instance>*>(&change);
    if (p[0])
        addInstance(p[0]);
    if (p[1])
        removeInstance(p[1]);
    boost::recursive_mutex::scoped_lock lock(mutex);
    dirty = true;
    pendingItems.clear();
    requestUpdate();
}
