// =============================================================================
// Commands__ControllerActions.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__ControllerActions.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);

void PrimaryControllerCommand::doIt(IDataState* state)
{
    applyController(1);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

void SecondaryControllerCommand::doIt(IDataState* state)
{
    applyController(2);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}
}
