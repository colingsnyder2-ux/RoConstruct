// =============================================================================
// DHTMLWindow__Exact_NativeAppLeaves2008DHTMLLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__Exact_NativeAppLeaves2008DHTMLLayout.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stddef.h>
#include "AppLeaves2008/DHTMLWindow2008.h"

struct DHTMLWindowLayout
{
    static int instanceSize() { return sizeof(RBX::Instance); }
    static int viewLock() { return offsetof(DHTMLWindow, viewLock); }
    static int view() { return offsetof(DHTMLWindow, view); }
    static int lockSize() { return sizeof(boost::recursive_mutex); }
};
int nativeDHTMLWindowInstanceSize() { return DHTMLWindowLayout::instanceSize(); }
int nativeDHTMLWindowViewLockOffset() { return DHTMLWindowLayout::viewLock(); }
int nativeDHTMLWindowViewOffset() { return DHTMLWindowLayout::view(); }
int nativeDHTMLWindowLockSize() { return DHTMLWindowLayout::lockSize(); }
int nativeDHTMLWindowMemberPointerSize() { return sizeof(&DHTMLWindow::show); }
