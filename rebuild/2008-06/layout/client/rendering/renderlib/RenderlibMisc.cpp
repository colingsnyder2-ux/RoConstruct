// =============================================================================
// RenderlibMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/RenderlibMisc.cpp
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

namespace RBX { namespace Render {

__int64 __cdecl GetCyclesDifference(void (__cdecl *func)(unsigned int), unsigned int arg)
{
    unsigned int startLo, startHi, endLo, endHi;
    __try
    {
        // INFERRED: timestamps kept in try-local 64-bit temporaries and split
        // into 32-bit halves only after the second rdtsc.
        unsigned __int64 s = __rdtsc();
        func(arg);
        unsigned __int64 e = __rdtsc();
        endHi = (unsigned int)(e >> 32);
        endLo = (unsigned int)e;
        startHi = (unsigned int)(s >> 32);
        startLo = (unsigned int)s;
    }
    __except (1)
    {
        // INFERRED: fault in func yields 0.
        return 0;
    }
    // INFERRED: the end-high term is a real multiply (__allmul); the start-high term is a shift.
    return (__int64)endHi * 4294967296LL
         - ((__int64)startHi << 32)
         - (__int64)startLo
         + (__int64)endLo;
}

} }

// INFERRED: minimal local declarations of the G3D types; no native headers were shown.
namespace G3D {

class Color3 {
public:
    float r, g, b;
    Color3() {}
    Color3(float R, float G, float B) : r(R), g(G), b(B) {}
    Color3 operator/(float s) const;   // ??K (operator/) at 0x514c40
};

class Vector3 {
public:
    float x, y, z;
    Vector3() {}
    Vector3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    Vector3 xyz() const;               // 0x514890
};

class GLight {
public:
    char storage[0x50];
    static GLight directional(const Vector3& toLight, const Color3& color,
                              bool castsShadows, bool specular);
};

class RenderDevice {
public:
    void enableLighting();
    void setAmbientLightColor(const Color3& c);
};

} // namespace G3D

using namespace G3D;

extern "C" int __fastcall fn_00478a00(void* self, int unusedEdx, int a1, int a2);

// INFERRED: unknown float globals (constants read from the original data section)
extern "C" float g_0081c434;
extern "C" float g_0081c3b8;
extern "C" float g_0081e704;
extern "C" float g_0082740c;

// INFERRED: layout of the lighting object at owner+0x2ec
struct LightingState {
    char pad0[0x18];
    Color3 colorA;        // +0x18
    Color3 colorB;        // +0x24
    char pad1[0x10];
    GLight* lights;       // +0x40
    int numLights;        // +0x44
    int allocLights;      // +0x48
    GLight* extraLights;  // +0x4c
    int numExtra;         // +0x50
};

struct LightingOwner {
    char pad0[0x2d9];
    bool flag;                  // +0x2d9
    char pad1[0x2ec - 0x2da];
    LightingState* lighting;    // +0x2ec
};

extern "C" void __fastcall fn_00502100(LightingOwner* self, int unusedEdx, RenderDevice* rd, bool addExtra)
{
    rd->enableLighting();

    LightingState* L = self->lighting;
    int i;
    for (i = 0; i < L->numLights; ++i) {
        fn_00478a00(rd, 0, i, (int)(L->lights + i));
        L = self->lighting;
    }

    if (addExtra) {
        L = self->lighting;
        for (i = 0; i < L->numExtra; ++i) {
            fn_00478a00(rd, 0, self->lighting->numLights + i, (int)(self->lighting->extraLights + i));
            L = self->lighting;
        }
    }

    L = self->lighting;
    Color3 sum(L->colorB.r + L->colorA.r,
               L->colorB.g + L->colorA.g,
               L->colorB.b + L->colorA.b);
    Color3 ambient = sum / g_0081c434;
    rd->setAmbientLightColor(ambient);

    L = self->lighting;
    int idx = L->numExtra * 2;
    Vector3 dir(g_0082740c, g_0081c3b8, g_0081e704);
    if (L->numExtra > 0) {
        Vector3 v = ((Vector3*)L->extraLights)->xyz();
        dir = Vector3(-v.x, -v.y, -v.z);
    }

    if (!self->flag)
        return;

    L = self->lighting;
    if (!(ambient.r == L->colorB.r && ambient.g == L->colorB.g && ambient.b == L->colorB.b)) {
        Color3 diff(L->colorB.r - ambient.r,
                    L->colorB.g - ambient.g,
                    L->colorB.b - ambient.b);
        GLight l = GLight::directional(dir, diff, false, true);
        fn_00478a00(rd, 0, idx, (int)&l);
        ++idx;
    }

    LightingState* M = self->lighting;
    if (!(ambient.r == M->colorA.r && ambient.g == M->colorA.g && ambient.b == M->colorA.b)) {
        Color3 diff(M->colorA.r - ambient.r,
                    M->colorA.g - ambient.g,
                    M->colorA.b - ambient.b);
        static Vector3 up(0.0f, 1.0f, 0.0f);
        GLight l = GLight::directional(up, diff, false, true);
        ++idx;
        fn_00478a00(rd, 0, idx, (int)&l);
    }
}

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

extern "C" int __fastcall fn_00503100(void* self, int unusedEdx, int a1); // INFERRED: G3D Array<const void*>::resize
extern "C" int __fastcall fn_004806b0(void* self, int unusedEdx, int a1); // INFERRED: G3D Array resize
extern "C" int __fastcall fn_0054bda0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0054ad30(void* self, int unusedEdx);

// INFERRED: unknown globals (static objects) in the original image
extern "C" char g_009738ac[];
extern "C" char g_009738c4[];
extern "C" char g_009738f0[];
extern "C" char g_009738fc[];
extern "C" char g_00973928[];
extern "C" char g_00973934[];

extern "C" void fn_00547f60()
{
    fn_00503100(g_009738f0, 0, 1);
    fn_00503100(g_009738fc, 0, 1);
    fn_0054bda0(g_00973934, 0, 1);
    fn_00503100(g_00973928, 0, 1);
    fn_004806b0(g_009738c4, 0, 1);
    *(int*)fn_0054ae90(g_009738c4, 0, 0) = 1;
    fn_0054ad30(g_009738ac, 0);
}

// INFERRED: layout from the disassembly. Members at 0x0 (base, filled by fn_0054bf50),
// 0xc list, 0x18 (fn_0054bfe0), 0x24 list, 0x30 HuffmanEncodingTree.
struct Fn54A9F0Obj;

extern "C" int __fastcall fn_0054bf50(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" int __fastcall fn_0054bfe0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00481520(void* self, int unusedEdx);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);

extern "C" Fn54A9F0Obj* __fastcall fn_0054a9f0(Fn54A9F0Obj* self, int unusedEdx)
{
    char* p = (char*)self;
    // INFERRED: disassembly pushes no stack args to fn_0054bf50 here; the callee
    // reads them as garbage, so pass zeros to keep the call shape.
    fn_0054bf50(p, 0, 0, 0, 0, 0, 0, 0);
    fn_00481520(p + 0xc, 0);
    fn_0054bfe0(p + 0x18, 0);
    fn_00481520(p + 0x24, 0);
    fn_004f0810(p + 0x30, 0);
    return self;
}

namespace boost {
    // ?call_once@boost@@YAXP6AXXZAAJ@Z
    void call_once(void (*func)(), long& flag);
}

// INFERRED: one-time init routine at 0x54ab60
extern "C" void fn_0054ab60();

// INFERRED: once-flag guarding the init
extern "C" long g_00973984;

// INFERRED: singleton pointer filled in by the init routine
extern "C" void* g_0097db44;

#pragma optimize("", off)

// INFERRED: singleton-style accessor: run one-time init guarded by the flag,
// then return the stored pointer.
extern "C" void* fn_0054ab40()
{
    boost::call_once(fn_0054ab60, g_00973984);
    return g_0097db44;
}

#pragma optimize("g", off)

// INFERRED: Member declaration aliases the native VAR constructor.
namespace G3D {
struct VARCtor {
    void construct();
};
}

#pragma comment(linker, "/alternatename:?construct@VARCtor@G3D@@QAEXXZ=??0VAR@G3D@@QAE@XZ")

extern "C" G3D::VARCtor g_009738d0;
extern "C" void __cdecl fn_007fc680();
extern "C" int __cdecl atexit(void (__cdecl*)());

extern "C" void __cdecl fn_007f2720()
{
    g_009738d0.construct();
    atexit(fn_007fc680);
}

#pragma optimize("g", off)

namespace G3D {
struct VAR { VAR(); char pad[1]; };
}

// INFERRED: global static VAR object constructed at startup, destructor registered via atexit
G3D::VAR g_00973940;
extern "C" void fn_007fc690(void);
extern "C" int __cdecl atexit(void (__cdecl *f)(void));

extern "C" void fn_007f2740(void)
{
    g_00973940.VAR::VAR();
    atexit(fn_007fc690);
}
