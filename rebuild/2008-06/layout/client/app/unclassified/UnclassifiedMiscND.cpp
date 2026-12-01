// =============================================================================
// AutoRecover_0063cc30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0063cc30.cpp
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

#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: minimal local stand-ins for boost::shared_ptr<RBX::Instance> and function_buffer.
// vtable slot 1 (+4) is dispose and slot 2 (+8) is destroy, so slot 0 is a destructor.
struct sp_counted_base2 {
    virtual ~sp_counted_base2() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
};

struct Instance;

struct InstancePtr {
    Instance* px;
    sp_counted_base2* pn;

    InstancePtr(const InstancePtr& o) : px(o.px), pn(o.pn) {
        if (pn) _InterlockedIncrement(&pn->use_count_);
    }
    ~InstancePtr() {
        if (pn) {
            if (_InterlockedDecrement(&pn->use_count_) == 0) {
                pn->dispose();
                if (_InterlockedDecrement(&pn->weak_count_) == 0)
                    pn->destroy();
            }
        }
    }
};

// INFERRED: the bound FlagStand* is at offset 0x10 of the function buffer.
struct function_buffer {
    char pad[0x10];
    int obj;
};

// INFERRED: thiscall on the bind_t's mf1 (ecx), args (FlagStand*, shared_ptr<Instance> by value).
extern "C" int __fastcall fn_005d2180(void* self, int unusedEdx, int a1, InstancePtr a2);

// INFERRED: destroys the by-value shared_ptr parameter on exit (callee-destroyed arg).
struct ParamGuard {
    InstancePtr* p;
    ~ParamGuard() { p->~InstancePtr(); }
};

// INFERRED: real signature is cdecl invoke(function_buffer&, shared_ptr<Instance>);
// declared per the required ABI and the stack arguments are read relative to the return address.
extern "C" void __fastcall fn_0063cc30(void* self, int unusedEdx)
{
    char* ra = (char*)_AddressOfReturnAddress();
    function_buffer& buf = **(function_buffer**)(ra + 4);
    InstancePtr* a0 = (InstancePtr*)(ra + 8);
    ParamGuard guard = { a0 };
    fn_005d2180(&buf, 0, buf.obj, *a0);
}
