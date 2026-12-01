// INFERRED: no project headers are available, so every type here is a local
// stand-in and every callee is an fn_<address> extern.

extern "C" __declspec(dllimport) unsigned int __stdcall glGetError(void);

// Callees (the thiscall ones are declared __fastcall with a dummy edx).
extern "C" int  __fastcall fn_00442cd0(void* self, int unusedEdx, int a1);        // List<RegisteredCommand>::Size
extern "C" void __cdecl    fn_004763d0(void* out, unsigned int size, int hint);   // VARArea::create
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);                // zeroPointer
extern "C" void* __fastcall fn_00502ab0(void* self, int unusedEdx, const void* src); // VAR::operator=

// INFERRED: ReferenceCountedPointer<VARArea> stand-in, one pointer wide.
struct RefPtr {
    void* p;
};
extern "C" RefPtr* __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src); // copy ctor
extern "C" void*   __fastcall fn_00502910(void* self, int unusedEdx, const void* arr, RefPtr area); // VAR ctor from Array
extern "C" int     __fastcall fn_00551400(void* self, int unusedEdx, int a1, RefPtr a2);

struct AreaRef {
    RefPtr r;
    AreaRef() { r.p = 0; }
    AreaRef(const AreaRef& o) { fn_004f0820(&r, 0, &o.r); }
    ~AreaRef() { fn_00502a70(&r, 0); }
};

// INFERRED: by-value RefPtr arguments are copy-constructed via fn_004f0820 at the call site.
struct RefPtrArg : RefPtr {
    RefPtrArg(const AreaRef& a) { fn_004f0820(this, 0, &a.r); }
};

// INFERRED: temporary VAR, at most 0x28 bytes (the stack slots are 0x28 apart).
struct VarTmp {
    char b[0x28];
    ~VarTmp() { fn_00502a70(this, 0); }
};

// INFERRED: global names and types are guesses; addresses are in the comments.
extern unsigned char g_renderBatchDirty;   // 0x9738a1
extern char g_batchVerts[];                // 0x9738f0
extern char g_batchArrayB[];               // 0x9738fc
extern char g_batchArrayC[];               // 0x973934
extern char g_batchArrayD[];               // 0x973928
extern char g_varA[];                      // 0x9738d0
extern char g_varB[];                      // 0x973940
extern char g_varC[];                      // 0x973960
extern char g_varD[];                      // 0x973908

extern "C" void fn_00548cb0()
{
    if (!g_renderBatchDirty) {
        return;
    }

    // Drain the GL error queue.
    unsigned int err = glGetError();
    while (err != 0) {
        err = glGetError();
    }

    AreaRef area;
    {
        int n = fn_00442cd0(g_batchVerts, 0, 0);
        fn_004763d0(&area.r, (unsigned int)(n * 0x2c + 0x400), 0);
    }

    {
        VarTmp t;
        fn_00502ab0(g_varA, 0, fn_00502910(&t, 0, g_batchVerts, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varB, 0, fn_00502910(&t, 0, g_batchArrayB, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varC, 0, (void*)fn_00551400(&t, 0, (int)g_batchArrayC, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varD, 0, fn_00502910(&t, 0, g_batchArrayD, RefPtrArg(area)));
    }

    g_renderBatchDirty = 0;
}

extern "C" int __fastcall fn_0054aca0(void* self, int unusedEdx, double a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, int tex);

// INFERRED: arg1 is the sret slot (ReferenceCountedPointer<Texture>*), arg2 is a float widened to double for the first callee.
extern "C" void* __fastcall fn_00548f80(void* self, int unusedEdx, void* ret, float f)
{
    int a = fn_0054aca0(self, 0, (double)f);
    int b = fn_0054ae90((char*)self + 0xc, 0, a);
    int q = fn_00540e80((void*)b, 0);
    fn_004e6030(ret, 0, q);
    return ret;
}

namespace G3D {
class RenderDevice {
public:
    void endIndexedPrimitives();
};
}

// INFERRED: global byte flag at 0x009738a1, name invented
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00549030(G3D::RenderDevice* device)
{
    if (g_flag_009738a1 == 0) {
        device->endIndexedPrimitives();
    }
}

#include <stdlib.h>

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats {
    void* px;
    void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter {
    int flag;
};

// RBX::Stats::StatsService::StatsService() at 0x00458520 (thiscall)
extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

// boost::shared_ptr<...>::shared_ptr<..., Creatable<Instance>::Deleter>(T*, Deleter) at 0x00456f10
// (thiscall, callee pops the 8 bytes of stack args)
extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
    SharedPtrStats result;
    CreatableDeleter deleter;
    deleter.flag = 0;

    void* mem = malloc(0x130);
    void* obj = 0;
    if (mem) {
        fn_00458520(mem, 0);
        obj = mem;
    }
    fn_00456f10(&result, 0, obj, deleter);
    return result;
}

// 004b3f30: explicit instantiation of the class the body at 004b3f30 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Replicator.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Network::Replicator,class boost::shared_ptr<class RBX::Reflection::DescribedBase> __cdecl(void),0>;

// INFERRED: the target is a bare thunk (single jmp to 0x00455ea0). Its signature is
// unknown, so both functions are declared with no parameters and the call compiles to a tail jump.
extern "C" void fn_00455ea0();

extern "C" void fn_00456400()
{
    fn_00455ea0();
}
