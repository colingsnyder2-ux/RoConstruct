// =============================================================================
// AutoRecover_00618cd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00618cd0.cpp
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

// INFERRED: minimal local stand-in for boost::shared_ptr<RBX::Instance>
// (px at +0, pn at +4), with inlined atomic refcounting as in the disassembly
// (use count at +4, weak count at +8, vtable slots 1 (dispose) and 2 (destroy)).
struct sp_counted_base_local {
    virtual void dummy0() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
};

struct InstanceSP {
    void* px;
    sp_counted_base_local* pn;

    InstanceSP(const InstanceSP& o) : px(o.px), pn(o.pn) {
        if (pn)
            _InterlockedIncrement(&pn->use_count_);
    }
    ~InstanceSP() {
        if (pn) {
            if (_InterlockedDecrement(&pn->use_count_) == 0) {
                pn->dispose();
                if (_InterlockedDecrement(&pn->weak_count_) == 0)
                    pn->destroy();
            }
        }
    }
};

// INFERRED: guard that releases the by-value shared_ptr parameter (callee-destroyed)
struct InstanceSPParamGuard {
    InstanceSP* p;
    ~InstanceSPParamGuard() { p->~InstanceSP(); }
};

extern "C" int __fastcall fn_005fda30(void* self, int unusedEdx, int a1, InstanceSP a2);

// boost::function void_function_obj_invoker1<bind_t<mf1<void,FlagStand,shared_ptr<Instance>>,...>>::invoke
// INFERRED: the real routine is static invoke(function_buffer&, shared_ptr<Instance>) with
// stack args; the required ABI here exposes no stack params, so the arguments are read
// relative to the return address (buf at +4, shared_ptr at +8).
extern "C" void __fastcall fn_00618cd0(void* self, int unusedEdx)
{
    char* ra = (char*)_AddressOfReturnAddress();
    char* buf = *(char**)(ra + 4);
    InstanceSPParamGuard g;
    g.p = (InstanceSP*)(ra + 8);
    fn_005fda30(buf, 0, *(int*)(buf + 0x10), *g.p);
}
