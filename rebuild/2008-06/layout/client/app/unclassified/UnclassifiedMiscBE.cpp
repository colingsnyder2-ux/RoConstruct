// INFERRED: no class header was provided, so a minimal G3D::Array<T> declaration is used.
// It exists only so the call mangles to ?resize@?$Array@PBX@G3D@@QAEXH@Z.
// The real definition lives elsewhere in the binary.
namespace G3D {
    template <class T>
    class Array {
    public:
        void resize(int n);
    private:
        // INFERRED: layout is irrelevant here; the function only forwards to resize(0).
        int m_dummy;
    };
}

// INFERRED: the function is unnamed, so it is exported under the fn_<addr> convention.
// It behaves like Array<const void*>::clear(), i.e. resize(0).
extern "C" void __fastcall fn_005527d0(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}

// INFERRED: the second stack argument is used both as a RakNet::BitStream (GetWriteOffset)
// and as a DataStructures::List<RegisteredCommand> (Size). This is probably COMDAT-folded
// code, so the argument is treated as an opaque pointer.
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);   // BitStream::GetWriteOffset
extern "C" unsigned int __fastcall fn_00442cd0(void* self, int unusedEdx); // List<RegisteredCommand>::Size
extern "C" int __fastcall fn_00552860(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00552830(void* self, int unusedEdx, int arg1, void* arg2)
{
    int writeOffset = fn_0071f210(arg2, 0);
    unsigned int size = fn_00442cd0(arg2, 0);
    return fn_00552860(self, 0, arg1, (int)size, writeOffset);
}

struct Obj552f10 { int pad; };
// INFERRED: local temp is ~0x28 bytes (ebp-0x38 .. ebp-0x10); layout unknown
struct Tmp552f10 { int v[10]; };

extern "C" int __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" int __fastcall fn_0054da40(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552fa0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552ff0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00547020(void* self, int unusedEdx);

extern "C" Obj552f10* __fastcall fn_00552f10(Obj552f10* self, int unusedEdx, int arg1)
{
    // INFERRED: by-value temp passed via stack slot, built by XMin call
    Tmp552f10 tmp;
    fn_0054e310(self, 0);
    fn_0054da40(self, 0);
    int r = fn_00552fa0(&tmp, 0);
    fn_00552ff0(self, 0, arg1, r);
    fn_00547020(&tmp, 0);
    return self;
}

#include <stdlib.h>

namespace G3D {
// INFERRED: minimal declaration; only the out-of-line default ctor is referenced
// (??0CoordinateFrame@G3D@@QAE@XZ at 0x4782d0).
class CoordinateFrame {
public:
    CoordinateFrame();
private:
    float storage[12];
};
}

// INFERRED: global G3D::CoordinateFrame object at 0x97386c
extern G3D::CoordinateFrame g_0097386c;
// INFERRED: exit-time destructor thunk for the global above (0x7fc640)
extern "C" void __cdecl fn_007fc640(void);

#pragma optimize("g", off)
extern "C" void fn_007f26a0(void)
{
    g_0097386c.G3D::CoordinateFrame::CoordinateFrame();
    atexit(fn_007fc640);
}

// INFERRED: static initializer: constructs a global at 0x9738f0, then registers its destructor via atexit.
#pragma optimize("g", off)
extern "C" int __fastcall fn_0054feb0(void* self);
extern "C" int __cdecl atexit(void (__cdecl *)(void));

extern "C" char g_009738f0[];

extern "C" void __cdecl fn_007fc650(void);

extern "C" void fn_007f26c0(void)
{
    fn_0054feb0(g_009738f0);
    atexit(fn_007fc650);
}

#pragma optimize("g", off)
extern "C" int __fastcall fn_00551600(void* self);
extern "C" void __cdecl fn_007fc660(void);
extern "C" int __cdecl _atexit(void (__cdecl *)(void));
extern "C" char g_00973934[];

extern "C" void fn_007f26e0(void)
{
    // INFERRED: callee is thiscall with no stack args actually pushed
    fn_00551600((void*)g_00973934);
    _atexit(fn_007fc660);
}
