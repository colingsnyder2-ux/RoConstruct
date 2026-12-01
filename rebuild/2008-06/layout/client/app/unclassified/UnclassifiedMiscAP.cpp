#include <stdlib.h>

// INFERRED: the two 12-byte by-value stack arguments look like member-function-pointer-style
// descriptors (code address, adjustor, 0), so they are modelled as a plain 3-dword struct.
struct Desc12 {
    int a;
    int b;
    int c;
};

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      Desc12 d1, Desc12 d2, int flags);

// INFERRED: the two descriptor code addresses are unknown functions in the original exe.
extern "C" void fn_005d7980(void);
extern "C" void fn_005dc150(void);

// INFERRED: the object at 0x97a328 is a global whose destructor is 0x7ff2c0 (registered via atexit).
extern "C" char g_0097a328[];
extern "C" void fn_007ff2c0(void);

extern "C" void fn_007f63f0(void)
{
    Desc12 d1 = { (int)&fn_005dc150, (int)0xfffffeb4, 0 };
    Desc12 d2 = { (int)&fn_005d7980, (int)0xfffffeb4, 0 };
    // INFERRED: the original was a __thiscall call, so edx is left holding whatever the
    // compiler had in it (the adjustor constant); pass that value as the dummy edx.
    fn_005da4e0(g_0097a328, (int)0xfffffeb4, "WalkToPart", "Control", d2, d1, 4);
    atexit(fn_007ff2c0);
}

// INFERRED: Three-word values represent member-function pointers.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005dc0c0();
extern "C" void fn_005d7510();
extern "C" void __cdecl fn_007ff420();
extern "C" char g_0097a4cc;

extern "C" void __fastcall fn_005da640(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer first, MemberPointer second, int flags);

extern "C" void __cdecl fn_007f6450()
{
    // INFERRED: Member-pointer roles and object type are unknown.
    MemberPointer second = { fn_005dc0c0, -332, 0 };
    MemberPointer first = { fn_005d7510, -332, 0 };

    fn_005da640(&g_0097a4cc, -332, "WalkToPoint", "Control", first, second, 4);
    atexit(fn_007ff420);
}

// INFERRED: Three-word values represent member function pointers.
struct MemberFunction {
    void (__cdecl *function)();
    int adjustment;
    int virtualBase;
};

extern "C" char g_0097a4e8;
extern "C" void __cdecl fn_005d74d0();
extern "C" void __cdecl fn_005dbf80();
extern "C" void __cdecl fn_007ff400();

extern "C" int __fastcall fn_005da710(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberFunction getter, MemberFunction setter, int flags);

extern "C" void __cdecl fn_007f64b0()
{
    MemberFunction getter = { fn_005d74d0, -332, 0 };
    MemberFunction setter = { fn_005dbf80, -332, 0 };
    fn_005da710(&g_0097a4e8, -332, "WalkDirection", "Control", setter, getter, 4);
    atexit(fn_007ff400);
}

// INFERRED: 12-byte by-value accessor, shaped like an MSVC member-function pointer
// for a class with virtual inheritance: {address, this-adjust, vbtable offset}.
struct MemberPtr12 {
    void* fn;
    int adj;
    int vb;
};

extern "C" int __fastcall fn_005da7e0(void* self, int unusedEdx, const char* name, const char* category, MemberPtr12 a, MemberPtr12 b, int flags);

extern "C" void fn_005dc090();
extern "C" void fn_005d7500();
extern "C" void fn_007ff3e0();

// INFERRED: global property descriptor object at 0x0097a2d8
extern "C" char g_0097a2d8[];

extern "C" void fn_007f6510()
{
    MemberPtr12 a;
    a.fn = (void*)&fn_005dc090;
    a.adj = -332;
    a.vb = 0;

    MemberPtr12 b;
    b.fn = (void*)&fn_005d7500;
    b.adj = -332;
    b.vb = 0;

    fn_005da7e0(g_0097a2d8, -332, "WalkRotationalVelocity", "Control", b, a, 4);
    atexit((void (__cdecl*)())fn_007ff3e0);
}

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
