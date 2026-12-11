// =============================================================================
// AutoRecover_00402480.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00402480.cpp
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
#include <stdexcept>

// INFERRED: derived class of std::logic_error (vtable 0x80b11c); ctor takes a string ref.
struct DerivedLogicError : public std::logic_error {
    DerivedLogicError(const std::string& msg);
};

DerivedLogicError::DerivedLogicError(const std::string& msg) : std::logic_error(msg) {}

extern "C" DerivedLogicError* __fastcall fn_00402480(DerivedLogicError* self, int unusedEdx, const std::string& msg) {
    return new (self) DerivedLogicError(msg);
}
