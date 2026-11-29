// =============================================================================
// AutoRecover_00596400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00596400.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>

// INFERRED: layout from the disassembly. +0 callback, +8 payload, +0x28 std::string, +0x48 int.
struct fn_00596400_Node;
typedef void (__cdecl *fn_00596400_Callback)(void* payload, std::string name, int value);

struct fn_00596400_Node {
    fn_00596400_Callback callback;
    char pad04[4];
    char payload[0x20];
    std::string name;
    int value;
};

extern "C" void fn_00596400(fn_00596400_Node** arg)
{
    fn_00596400_Node* n = *arg;
    n->callback(n->payload, n->name, n->value);
}
