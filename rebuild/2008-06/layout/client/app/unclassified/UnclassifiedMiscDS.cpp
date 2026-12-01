// INFERRED: every callee is declared as an fn_<address> extern, because no native headers were shown.
// INFERRED: the callee names in the disassembly comments are mislabeled by identical-code folding, so the real roles are guessed from usage.
// INFERRED: 0x71f210 is a smart-pointer get(), 0x4dc3d0 is empty(), 0x502a70 is zeroPointer(), 0x540f20 is iterator operator!=.
// INFERRED: exception-unwind state is not reproduced; the smart pointers are released by explicit calls.
// INFERRED: g_009738f0 is a global object (list of vertices) used as a 'this' pointer.

struct V3 { float x, y, z; };
struct Iter { int a, b; };

extern "C" char g_009738f0[];

extern "C" const V3* fn_00510960();
extern "C" V3* __fastcall fn_00514be0(V3* self, int unusedEdx, const V3* src);
extern "C" V3* __fastcall fn_00483410(const V3* self, int unusedEdx, V3* ret);
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00553850(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00542710(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00542990(void* self, int unusedEdx);
extern "C" int __fastcall fn_00548f80(void* self, int unusedEdx, void* out, float t);
extern "C" bool __fastcall fn_00540f20(void* self, int unusedEdx, void* other);
extern "C" void** __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" bool __fastcall fn_004dc3d0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" unsigned __fastcall fn_00442cd0(void* self, int unusedEdx);
extern "C" int* __fastcall fn_0047f7e0(void* self, int unusedEdx, int i);
extern "C" V3* __fastcall fn_00518b80(void* self, int unusedEdx, int i);
extern "C" V3* __fastcall fn_004766a0(void* self, int unusedEdx, V3* ret, const V3* p);
extern "C" V3* __fastcall fn_00525e60(V3* self, int unusedEdx, V3* ret, const V3* o);
extern "C" V3* __fastcall fn_00525e00(V3* self, int unusedEdx, V3* ret, const V3* o);

typedef void* (__thiscall *VFn1)(void* self, void* out);
typedef void* (__thiscall *VFn0)(void* self);

extern "C" void fn_00547440(void* self, V3* lo, V3* hi)
{
    V3 negInf;
    Iter end;
    Iter it;

    fn_00514be0(lo, 0, fn_00510960());
    fn_00514be0(hi, 0, fn_00483410(fn_00510960(), 0, &negInf));

    fn_0054c1d0(self, 0, &end);
    fn_00553850(self, 0, &it);

    for (;; fn_00542710(&it, 0))
    {
        if (!fn_00540f20(&it, 0, &end))
            break;

        void* elem = fn_00542990(&it, 0);

        void* ref1[1];
        void** o1 = fn_0071f210(elem, 0);
        ((VFn1)((void**)*o1)[6])(o1, ref1);
        if (fn_004dc3d0(ref1, 0)) {
            fn_00502a70(ref1, 0);
            continue;
        }

        void** o2 = fn_0071f210(elem, 0);
        void* cframe = ((VFn0)((void**)*o2)[7])(o2);

        void* ref2[1];
        fn_00548f80(fn_0071f210(ref1, 0), 0, ref2, 0.0f);

        char* list = (char*)fn_0071f210(ref2, 0) + 0xc;
        for (int i = 0; i < (int)fn_00442cd0(list, 0); ++i)
        {
            int idx = *fn_0047f7e0(list, 0, i);
            V3* vert = fn_00518b80((void*)g_009738f0, 0, idx);
            V3 w;
            V3 tmp;
            fn_004766a0(cframe, 0, &w, vert);
            fn_00514be0(hi, 0, fn_00525e60(hi, 0, &tmp, &w));
            fn_00514be0(lo, 0, fn_00525e00(lo, 0, &tmp, &w));
        }

        fn_00502a70(ref2, 0);
        fn_00502a70(ref1, 0);
    }
}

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

#pragma optimize("g", off)
struct HuffmanEncodingTreeNode;
namespace DataStructures {
template <class T>
class CircularLinkedList {
public:
    CircularLinkedList();
    char pad[12];
};
}

// INFERRED: tag type for an in-place construction helper (no matching delete -> no EH cleanup)
struct InPlaceTag {};
inline void* operator new(unsigned int, InPlaceTag* p) { return p; }

// INFERRED: global list instance at 0x009738c4
extern DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_009738c4;
extern "C" void __cdecl fn_007fc6c0(void);
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static-initializer; the global is constructed in place by a direct call
extern "C" void fn_007f27a0(void)
{
    new ((InPlaceTag*)&g_009738c4) DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>();
    atexit(fn_007fc6c0);
}
