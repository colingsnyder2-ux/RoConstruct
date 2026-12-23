// =============================================================================
// WorkspaceStatus.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/WorkspaceStatus.cpp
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
