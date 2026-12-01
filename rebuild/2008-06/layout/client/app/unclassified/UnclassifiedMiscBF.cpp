#include <new>

// INFERRED: no class header was provided, so Vector3 is declared locally.
// The declaration is out-of-line so the call binds to ??0Vector3@G3D@@QAE@XZ.
namespace G3D {
class Vector3 {
public:
    float x, y, z;
    Vector3();
};
}

// INFERRED: the owning class is unknown. It holds a Vector3 at offset 0 and a
// sub-object at offset 0xc, whose initializer is fn_00540560.
struct Obj552fa0 {
    G3D::Vector3 v;      // offset 0
    char sub[1];         // offset 0xc (INFERRED: opaque member)
};

extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

extern "C" Obj552fa0* __fastcall fn_00552fa0(Obj552fa0* self, int unusedEdx)
{
    new (&self->v) G3D::Vector3();
    fn_00540560(reinterpret_cast<char*>(self) + 0xc, 0);
    return self;
}

// INFERRED: layout from offsets only (+0xc input, +0x10 result)
struct Fn552ff0Obj {
    int pad0[3];
    int f0c;
    int f10;
};

extern "C" unsigned char __fastcall fn_00553160(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005531e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00542500(void* self, int unusedEdx);

extern "C" void __fastcall fn_00552ff0(Fn552ff0Obj* self, int unusedEdx, int a1, int a2)
{
    if (fn_00553160(self, 0, a1)) {
        try {
            self->f10 = fn_005531e0(self, 0, self->f0c, a1, a2);
        } catch (...) {
            fn_00542500(self, 0);
            throw;
        }
    }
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

#pragma optimize("g", off)
struct HuffmanEncodingTreeNode;
namespace DataStructures {
template <class T> struct CircularLinkedList { CircularLinkedList(); };
}
extern DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_00973928;
extern "C" int __cdecl atexit(void (__cdecl *fn)(void));
extern "C" void __cdecl fn_007fc670(void);

// INFERRED: static-initializer for a global CircularLinkedList instance
extern "C" void fn_007f2700(void)
{
    g_00973928.CircularLinkedList<HuffmanEncodingTreeNode*>::CircularLinkedList();
    atexit(fn_007fc670);
}

// INFERRED: global G3D::CoordinateFrame object at 0x97386c
extern G3D::CoordinateFrame g_009738ac;
// INFERRED: exit-time destructor thunk for the global above (0x7fc640)
extern "C" void __cdecl fn_007fc6d0(void);

#pragma optimize("g", off)
extern "C" void fn_007f27c0(void)
{
    g_009738ac.G3D::CoordinateFrame::CoordinateFrame();
    atexit(fn_007fc6d0);
}
