// =============================================================================
// robloxreportview.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/robloxreportview.cpp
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

namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global holding the declared Name's address at 0x00973ec4
extern const RBX::Name* g_00973ec4;

extern "C" void fn_007f2bd0()
{
    g_00973ec4 = &RBX::Name::declare("Name", 3000);
}

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for it.
// The header 'v8datamodel/ServiceProvider.h' does not exist in native-headers, so I declare it directly.
extern "C" unsigned int fn_00572690();

// INFERRED: function-local static initialized once with ServiceProvider::newIndex()
extern "C" unsigned int fn_00455ea0()
{
    static unsigned int value = fn_00572690();
    return value;
}
