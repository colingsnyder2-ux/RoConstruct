// =============================================================================
// AutoRecover_0061f350.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0061f350.cpp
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

#include "LuaBridge2008/LuaSignalBridge2008.h"

// INFERRED: the header excerpt declares no ~WaitScriptSlot(), so the vendor
// destructor is the implicit one. It cannot be defined out of line (C2600).
// The implicit destructor destroys waitThread (ThreadRef at +8), then the
// Slot base releases its shared count at +4 via the inlined atomic decrements.
// INFERRED: to make the compiler emit that implicit destructor as the real
// symbol ??1WaitScriptSlot@@QAE@XZ, I odr-use it from a helper while
// auto-inlining is disabled. This forces an out-of-line copy.
// The helper uses a C++ name (not fn_0061f350), so it does not clash with the
// target's thiscall signature.
#pragma auto_inline(off)
void keep_WaitScriptSlot_dtor(WaitScriptSlot* p)
{
    p->WaitScriptSlot::~WaitScriptSlot();
}
#pragma auto_inline(on)
