// =============================================================================
// EnumPropDescriptor_SurfaceType.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/EnumPropDescriptor_SurfaceType.cpp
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
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)

extern "C" char g_0097b11c[];
// INFERRED: Local_005ee860 stands in for the unnamed owner class; member at +0x1c is an object with a vtable whose slot 3 (+0xc) is the setter.
struct Local_005ee860_Setter {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void set(const void* object, const int* value);
};

struct Local_005ee860 {
    unsigned char pad[0x1c];
    Local_005ee860_Setter* access;
};

// INFERRED: fn_005ed300 is a true __thiscall member (ecx only, no edx setup in caller).
struct Local_005ee860_Table {
    bool fn_005ed300(const void* name, int* out);
};

extern "C" void __cdecl fn_005ed620();
extern "C" Local_005ee860_Table* __cdecl fn_005ed5c0();

extern "C" bool __fastcall fn_005ee860(Local_005ee860* self, int unusedEdx, const void* object, const void* name)
{
    int value;
    boost::call_once(fn_005ed620, *reinterpret_cast<long*>(g_0097b11c));
    Local_005ee860_Table* table = fn_005ed5c0();
    if (table->fn_005ed300(name, &value)) {
        self->access->set(object, &value);
        return true;
    }
    return false;
}
