// =============================================================================
// AutoRecover_007f66f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f66f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

// INFERRED: Accessor descriptors contain a code address, adjustment, and zero.
struct Accessor
{
    void* function;
    int adjustment;
    int zero;
};

extern "C" int __fastcall fn_005da980(
    void* self, int unusedEdx, const char* name, const char* category,
    Accessor getter, Accessor setter, int flags);

extern "C" void fn_005d74b0();
extern "C" void fn_005dbe70();
extern "C" void __cdecl fn_007ff380();

namespace RBX
{
    // INFERRED: Descriptor size is based on adjacent property addresses.
    struct HealthProperty
    {
        char storage[28];

        __forceinline HealthProperty()
        {
            Accessor setter = { (void*)&fn_005dbe70, -332, 0 };
            Accessor getter = { (void*)&fn_005d74b0, -332, 0 };
            fn_005da980(this, -332, "Health", "Game", getter, setter, 5);
            atexit(fn_007ff380);
        }
    };

    HealthProperty propHealth;
}
