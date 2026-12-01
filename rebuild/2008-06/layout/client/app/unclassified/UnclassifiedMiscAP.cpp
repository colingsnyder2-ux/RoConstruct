#include <stdlib.h>

// INFERRED: 12-byte by-value descriptor (function pointer, this-adjust, zero), passed on the stack
struct Local_007f6570 {
    void* fn;
    int adj;
    int zero;
};

extern "C" void fn_005dc270();
extern "C" void fn_005d7520();
extern "C" void fn_007ff3c0();
extern "C" char g_0097a26c[];

// INFERRED: the 9 stack arguments are two strings, two 12-byte structs and the int 4
extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx,
                                      const char* name, const char* group,
                                      Local_007f6570 b, Local_007f6570 a, int flags);

extern "C" void fn_007f6570()
{
    // INFERRED: edx still holds the adjust value (-332) at the call, so it is passed as the dummy edx
    const int adj = -332;

    Local_007f6570 a;
    a.fn = (void*)fn_005dc270;
    a.adj = adj;
    a.zero = 0;

    Local_007f6570 b;
    b.fn = (void*)fn_005d7520;
    b.adj = adj;
    b.zero = 0;

    fn_005da8b0(g_0097a26c, adj, "Jump", "Control", b, a, 4);
    atexit(fn_007ff3c0);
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

#include <string>

namespace RBX {
class Instance {
public:
    Instance* findFirstChildByName(const std::string& name) const;
};
}

// INFERRED: owner class is unknown; only the Instance* at offset 0x104 matters.
struct Fn5d7a90Owner {
    char pad[0x104];
    RBX::Instance* instance;
};

extern "C" RBX::Instance* __fastcall fn_005d7a90(Fn5d7a90Owner* self, int unusedEdx)
{
    // INFERRED: the original loads the pointer into a register for the null test and
    // reloads it from the member after the string temporary is built. A local copy used
    // only for the test reproduces that load pattern.
    RBX::Instance* p = self->instance;
    return p
        ? self->instance->findFirstChildByName(std::string("Right Arm"))
        : 0;
}

// INFERRED: the disassembly's callee comment names SignalDesc<RunService, void(float)>'s
// constructor, but the target's own symbol is SignalDesc<Humanoid, void(float)>, so I declare it by hand here.
// INFERRED: the object is at 0x97a504 and the constructor and atexit helper are at the addresses shown.

namespace RBX {
class Humanoid;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}
class Humanoid {
public:
    static Reflection::SignalDesc<Humanoid, void(float)> event_Running;
};
Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Running("Running", "speed");
}
