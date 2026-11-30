// =============================================================================
// Roblox__Exact_NativeAppLeaves2008Layout3.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/Roblox__Exact_NativeAppLeaves2008Layout3.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stddef.h>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/IDEDocManager2008.h"

int nativeDHTMLWindowServiceSize() { return sizeof(DHTMLWindowService); }
int nativeDHTMLWindowServiceInstanceSize() { return sizeof(RBX::Instance); }
struct IDEDocManagerLayout : CIDEDocManager {
    static void check();
};
void IDEDocManagerLayout::check()
{
    typedef char Base[sizeof(CDocManager) == 0x20 ? 1 : -1];
    typedef char Browser[offsetof(IDEDocManagerLayout, browserTemplate) == 0x20 ? 1 : -1];
    typedef char Play[offsetof(IDEDocManagerLayout, playTemplate) == 0x24 ? 1 : -1];
    typedef char Script[offsetof(IDEDocManagerLayout, scriptTemplate) == 0x28 ? 1 : -1];
    typedef char Objects[offsetof(IDEDocManagerLayout, objectBrowserTemplate) == 0x2c ? 1 : -1];
}
int nativeIDEDocManagerSize() { return sizeof(CIDEDocManager); }
