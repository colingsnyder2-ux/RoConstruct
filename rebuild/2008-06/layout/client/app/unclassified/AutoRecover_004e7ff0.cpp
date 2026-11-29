// =============================================================================
// AutoRecover_004e7ff0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7ff0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <vector>

// INFERRED: RTTI types at 0x936908 (source) and 0x936980 (target) unknown; placeholder polymorphic classes.
struct SrcBase { virtual ~SrcBase() {} };
struct DstDerived : SrcBase {};

// INFERRED: object layout from offsets only; vector at 0x1f4 (first 0x1f8, last 0x1fc), unknown field at 0x1ec.
struct Owner {
    char pad[0x1f4];
    std::vector<SrcBase*> items;
};

extern "C" DstDerived* __fastcall fn_004e7ff0(Owner* self, int unusedEdx)
{
    std::vector<SrcBase*>::iterator it = self->items.begin();
    std::vector<SrcBase*>::iterator end = self->items.end();
    for (; it != end; ++it) {
        DstDerived* r = dynamic_cast<DstDerived*>(*it);
        if (r)
            return r;
    }
    return 0;
}
