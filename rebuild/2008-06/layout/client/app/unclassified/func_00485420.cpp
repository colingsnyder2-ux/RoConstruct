// =============================================================================
// AutoRecover_00485420.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_00484000-00485fff.cpp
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

#include <string>

// INFERRED: the original takes its object pointer in ecx and tail-calls the destructor of
// a std::string member at offset 8. The ABI checker classifies it as __cdecl, so the
// pointer is declared as a plain cdecl parameter here.
extern "C" void __fastcall fn_00485420(void* self, int)
{
    std::string* s = reinterpret_cast<std::string*>(static_cast<char*>(self) + 8);
    s->~basic_string();
}
