// INFERRED: the two 12-byte by-value arguments are virtual-inheritance style
// member-function-pointer triples {code address, adjustment, index}.
struct RbxMemberPtr
{
    void* fn;
    int adj;
    int idx;
};

// INFERRED: getter / setter thunks referenced by address only.
extern "C" void fn_005dc480();
extern "C" void fn_005d8c10();

// INFERRED: the callee takes (name, category, setter, getter, flag) after 'this'.
extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      RbxMemberPtr setter, RbxMemberPtr getter,
                                      int flag);

namespace RBX {

// INFERRED: the property descriptor type is unknown; this stand-in has a non-trivial
// destructor so the compiler emits the atexit registration.
struct PropLeftLegType
{
    char storage[0x40]; // INFERRED: size unknown
    PropLeftLegType()
    {
        RbxMemberPtr getter = { (void*)&fn_005dc480, -332, 0 };
        RbxMemberPtr setter = { (void*)&fn_005d8c10, -332, 0 };
        fn_005da4e0(this, 0, "LeftLeg", "Data", setter, getter, 1);
    }
    ~PropLeftLegType(); // INFERRED: defined elsewhere (0x7ff2e0 stub calls it)
};

PropLeftLegType propLeftLeg;

}

#include <stdlib.h>

// INFERRED: 12-byte by-value member-function-pointer-like struct {fn, this-adjust, vbtable-offset}
struct MemFnPtr12 {
    void* fn;
    int adj;
    int vb;
};

extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx,
                                      const char* a1, const char* a2,
                                      MemFnPtr12 a3, MemFnPtr12 a4, int a5);

extern "C" void fn_005dc230();
extern "C" void fn_005d7540();
// INFERRED: global object constructed in place at 0x97a5c0
extern "C" char g_0097a5c0[];
// atexit destructor stub
extern "C" void fn_007ff340();

extern "C" void fn_007f6690()
{
    // INFERRED: edx is not set up for the call in the original; the adjust value is already in edx
    int adj = -332;
    MemFnPtr12 setter;
    setter.fn = (void*)&fn_005dc230;
    setter.adj = adj;
    setter.vb = 0;
    MemFnPtr12 getter;
    getter.fn = (void*)&fn_005d7540;
    getter.adj = adj;
    getter.vb = 0;
    fn_005da8b0(g_0097a5c0, adj, "Strafe", "Control", getter, setter, 4);
    atexit((void (__cdecl *)(void))fn_007ff340);
}

// INFERRED: the two 12-byte by-value arguments are member-function-pointer-like
// descriptors (code pointer, adjustor, 0). Their real types are unknown.
struct FnDesc {
    void* fn;
    int   adj;
    int   zero;
};

extern "C" int __fastcall fn_005da980(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      FnDesc a, FnDesc b, int flags);

// INFERRED: the code addresses stored in the descriptors (unknown accessor thunks)
extern "C" void fn_005dbf10(void);
extern "C" void fn_005d74c0(void);

namespace RBX {

// INFERRED: property descriptor type; its constructor is the callee fn_005da980.
// The compiler-generated `dynamic initializer for 'propMaxHealth'' is the target.
struct PropMaxHealthT {
    char storage[64];
    PropMaxHealthT()
    {
        FnDesc getter = { (void*)&fn_005dbf10, (int)0xfffffeb4, 0 };
        FnDesc setter = { (void*)&fn_005d74c0, (int)0xfffffeb4, 0 };
        fn_005da980(this, 0, "MaxHealth", "Game", setter, getter, 5);
    }
    // INFERRED: non-trivial destructor defined elsewhere; the compiler-generated
    // atexit stub (0x7ff360) calls it.
    ~PropMaxHealthT();
};

PropMaxHealthT propMaxHealth;

}

#include <new>

namespace RBX {
class RunService;
namespace Reflection {
template<class C, class S>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    char pad[64]; // INFERRED: size unknown
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> StrafingDesc;

// INFERRED: global signal descriptor at 0x97a348
extern StrafingDesc g_0097a348;

// INFERRED: atexit destructor thunk for g_0097a348 at 0x7ff500
extern "C" void __cdecl fn_007ff500(void);

extern "C" void __cdecl fn_007f6910(void)
{
    new (&g_0097a348) StrafingDesc("Strafing", "active");
    atexit(fn_007ff500);
}

extern "C" void fn_005dc2f0();
extern "C" void fn_005d7550();
extern "C" void fn_007ff3a0();

// INFERRED: 12-byte by-value record {function, adjustor, 0} (member-pointer-like).
struct MemberFnRec {
    void* fn;
    int adj;
    int zero;
};

extern "C" int __fastcall fn_005da640(void* self, int unusedEdx,
                                      const char* a1, const char* a2,
                                      MemberFnRec a3, MemberFnRec a4, int a5);

// INFERRED: global object constructed at 0x0097a4b0 (static property descriptor)
extern char g_0097a4b0[];

extern "C" void fn_007f65d0()
{
    MemberFnRec getter;
    getter.fn = (void*)&fn_005dc2f0;
    getter.adj = -332;
    getter.zero = 0;

    MemberFnRec setter;
    setter.fn = (void*)&fn_005d7550;
    setter.adj = -332;
    setter.zero = 0;

    // INFERRED: edx is left holding -332 by the original (thiscall); reuse it as the dummy.
    fn_005da640(g_0097a4b0, -332, "TargetPoint", "Control", setter, getter, 4);
    atexit((void (__cdecl *)())fn_007ff3a0);
}
