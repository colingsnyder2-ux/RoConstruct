// =============================================================================
// WorkspaceStatus.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/WorkspaceStatus.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/standardout.h"

void __cdecl reportWorkspaceStatus(unsigned short status, const char* message)
{
    switch (status) {
    case 0:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
        break;
    case 1:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
        break;
    case 4:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
        break;
    case 8:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
        break;
    case 16:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
        break;
    }
}
