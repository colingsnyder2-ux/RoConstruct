// =============================================================================
// AutoRecover_007ff100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff100.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: BoundProp<BrickColor,1> modelled minimally; member at +0x18 is a heap pointer, vtable at +0.
struct PropBase {
    virtual ~PropBase() {}
};

struct HeapHolder {
    char* p;
    ~HeapHolder() throw() {
        if (p)
            ::operator delete(p);
    }
};

struct BoundPropModel : PropBase {
    int pad[5];
    HeapHolder heapMember;
    virtual ~BoundPropModel() throw() {}
};

extern BoundPropModel g_prop_RightArmColor;

extern "C" void __cdecl fn_007ff100(void)
{
    g_prop_RightArmColor.~BoundPropModel();
}
