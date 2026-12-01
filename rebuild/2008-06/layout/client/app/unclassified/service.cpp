// =============================================================================
// AutoRecover_00572e40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00572e40.cpp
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

#include <intrin.h>

// INFERRED: minimal boost::shared_ptr layout (px, pn) with the sp_counted_base
// vtable used by the disassembly: slot 1 = dispose, slot 2 = destroy;
// use count at +4, weak count at +8.
namespace RBX { class Instance; }

struct SpCountedBase {
    virtual void unused0() = 0;
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count;
    long weak_count;
};

struct InstancePtr {
    RBX::Instance* px;
    SpCountedBase* pn;
    InstancePtr() : px(0), pn(0) {}
    ~InstancePtr()
    {
        if (pn) {
            if (_InterlockedExchangeAdd(&pn->use_count, -1) == 1) {
                pn->dispose();
                if (_InterlockedExchangeAdd(&pn->weak_count, -1) == 1)
                    pn->destroy();
            }
        }
    }
};

// INFERRED: ServiceProvider::findServiceByClassName stdcall (out, name), no this in ecx
extern "C" InstancePtr* __stdcall fn_00572a90(InstancePtr* out, const void* className);
// AbstractFactoryProduct<Instance>::create, cdecl (out, name)
extern "C" InstancePtr* __cdecl fn_00420190(InstancePtr* out, const void* className);

// INFERRED: target is unnamed
extern "C" InstancePtr* __stdcall fn_00572e40(InstancePtr* result, const void* className)
{
    InstancePtr found;
    fn_00572a90(&found, className);
    if (found.px) {
        result->px = found.px;
        result->pn = found.pn;
        if (found.pn)
            _InterlockedExchangeAdd(&found.pn->use_count, 1);
    } else {
        fn_00420190(result, className);
    }
    return result;
}
