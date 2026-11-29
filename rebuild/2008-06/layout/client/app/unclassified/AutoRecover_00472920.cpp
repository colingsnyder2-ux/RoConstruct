// =============================================================================
// AutoRecover_00472920.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00472920.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdexcept>
#include <string>

struct __declspec(novtable) Local_472920 : public std::runtime_error
{
    std::string reason;
    std::string filename;
    __forceinline ~Local_472920() {}
};

extern "C" void __fastcall fn_00472920(Local_472920* self, int unusedEdx)
{
    self->Local_472920::~Local_472920();
}
