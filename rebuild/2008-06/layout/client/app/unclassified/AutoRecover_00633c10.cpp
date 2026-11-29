// =============================================================================
// AutoRecover_00633c10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00633c10.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>
// INFERRED: boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone();
// operator new = fn_006a0920 (cdecl, only the size is passed); copy ctor body = fn_00633ba0.
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00633ba0(void* self, int unusedEdx, int a1);

struct Local_00633c10
{
    int vtbl;
    int held[9];

    // INFERRED: the original new-expression has an EH frame, so operator new/delete are class-scope.
    static void* operator new(unsigned int size) { return (void*)fn_006a0920((int)size); }
    static void operator delete(void*) {}

    Local_00633c10(char* src) { fn_00633ba0(this, 0, (int)src); }
};

extern "C" Local_00633c10* __fastcall fn_00633c10(char* self, int unusedEdx)
{
    return new Local_00633c10(self + 8);
}
