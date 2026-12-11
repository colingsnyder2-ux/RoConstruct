// =============================================================================
// AutoRecover_00401110.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00401110.cpp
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

// INFERRED: the target is unnamed (func_00401110), so it is defined as fn_00401110 with C linkage.
// INFERRED: in the vendor source this is G3D::MemoryManager::free(void*). It is a thiscall member
// INFERRED: the callee ??3@YAXPAX@Z is ::operator delete(void*).
#include <new>
#include <stddef.h>

extern "C" void __stdcall fn_00401110(void* ptr) {
    ::operator delete(ptr);
}
