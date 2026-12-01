// INFERRED: no class header was available. The target is a compiler-generated
// adjustor thunk (this -= 16, then jump to the real vector deleting destructor).
// To make MSVC emit it, SoundServiceStatsItem needs a secondary polymorphic base
// at offset 16 whose virtual destructor it overrides. The layout below is a guess.

struct SoundStatsPrimaryBase {
    virtual ~SoundStatsPrimaryBase() {}
    int pad[3]; // INFERRED: fills the primary base to 16 bytes so the second base sits at +16
};

struct SoundStatsSecondaryBase {
    virtual ~SoundStatsSecondaryBase() {}
};

class SoundServiceStatsItem : public SoundStatsPrimaryBase, public SoundStatsSecondaryBase {
public:
    SoundServiceStatsItem();
    virtual ~SoundServiceStatsItem();
    int value; // INFERRED
};

// Out-of-line definitions force the vtable and the destructor thunks to be emitted.
SoundServiceStatsItem::SoundServiceStatsItem()
    : value(0)
{
}

SoundServiceStatsItem::~SoundServiceStatsItem()
{
}

// INFERRED: no class header was available. The target is a compiler-generated
// vtable thunk, `sub ecx,0x14 ; jmp TextDisplay::`vector deleting destructor'`.
// It exists because TextDisplay has a secondary base with a virtual destructor
// at offset 20. I reconstruct that layout so the compiler generates the thunk.
namespace RBX {

// INFERRED: primary base: vptr + 16 bytes of data, so the next base sits at offset 20
struct TextDisplayPrimaryBase {
    int data[4];
    virtual void primaryVirtual() {}
};

// INFERRED: secondary base with a virtual destructor, at offset 20 in TextDisplay
struct TextDisplaySecondaryBase {
    virtual ~TextDisplaySecondaryBase() {}
};

class TextDisplay : public TextDisplayPrimaryBase, public TextDisplaySecondaryBase {
public:
    int member;
    TextDisplay();
    virtual ~TextDisplay();   // INFERRED: defined elsewhere in the original unit
};

// Defining the constructor makes the compiler emit the vtable, the vector
// deleting destructor, and the adjustor{20} thunk for the secondary base.
TextDisplay::TextDisplay() : member(0) {}

} // namespace RBX

// 006d06f0: explicit instantiation of the class the body at 006d06f0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <XTToolkitPro.h>

template class CXTPBatchAllocManagerT<class CXTPReportRowAllocator,struct CXTPReportGroupRow_BatchData>;

// INFERRED: the target is a compiler-generated adjustor thunk (sub ecx,0x14 / jmp to the
// primary vector deleting destructor). It cannot be written by hand without inline asm,
// so I model the class layout that makes MSVC emit it: a 0x14-byte polymorphic primary
// base plus a second polymorphic base at +0x14 with a virtual destructor.
// A constructor is defined out of line so that the vftables, and with them the
// destructor thunk, are emitted. All base names, members and bodies are guesses.

namespace RBX {
namespace Stats {

class ItemBase {
public:
    ItemBase() {}
    virtual ~ItemBase() {}
    char data[16];   // INFERRED: padding so the secondary base lands at +0x14
};

class ItemInterface {
public:
    ItemInterface() {}
    virtual ~ItemInterface() {}
};

class TypedMemItem : public ItemBase, public ItemInterface {
public:
    TypedMemItem();
    virtual ~TypedMemItem();
};

TypedMemItem::TypedMemItem() {}
TypedMemItem::~TypedMemItem() {}

} // namespace Stats
} // namespace RBX

#include <math.h>

// INFERRED: the original was built with /fp:fast semantics (inline fsqrt, no float spills),
// but the fixed flag line has no /fp:fast, so request it for this translation unit.
#pragma float_control(precise, off)

// INFERRED: minimal local G3D::Vector3 / G3D::Line layout (no native header available).
namespace G3D {

class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vector3& operator=(const Vector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    float squaredMagnitude() const {
        return x * x + y * y + z * z;
    }

    Vector3 direction() const {
        const float lenSquared = squaredMagnitude();
        const float invSqrt = 1.0f / (float)sqrt((double)lenSquared);
        return Vector3(x * invSqrt, y * invSqrt, z * invSqrt);
    }
};

class Line {
protected:
    Vector3 _point;
    Vector3 _direction;

    Line(const Vector3& point, const Vector3& direction);

public:
    virtual ~Line();
};

Line::Line(const Vector3& point, const Vector3& direction) {
    _point = point;
    _direction = direction.direction();
}

}

// INFERRED: no class headers were provided, so the layout is reconstructed.
// The target is a compiler-generated adjustor thunk: sub ecx,0x288 followed by
// a jmp to Workspace::`vector deleting destructor'. The compiler emits it
// because a secondary base at offset 648 has a virtual destructor that
// Workspace overrides. Defining Workspace with that layout and a virtual
// destructor makes the compiler emit the thunk. The constructor is only
// there to force the vtable to be emitted.

namespace RBX {

// INFERRED: primary base, 648 bytes in total (vptr plus 644 bytes of data).
class WorkspacePrimaryBase {
public:
    virtual ~WorkspacePrimaryBase() {}
    char pad[644];
};

// INFERRED: secondary base placed at offset 0x288 (648).
class WorkspaceSecondaryBase {
public:
    virtual ~WorkspaceSecondaryBase() {}
    int field;
};

class Workspace : public WorkspacePrimaryBase, public WorkspaceSecondaryBase {
public:
    Workspace();
    virtual ~Workspace();
    int extra;
};

Workspace::Workspace()
{
    extra = 0;
}

Workspace::~Workspace()
{
}

} // namespace RBX

// INFERRED: the target is unnamed (func_00401110), so it is defined as fn_00401110 with C linkage.
// INFERRED: in the vendor source this is G3D::MemoryManager::free(void*). It is a thiscall member
// that never uses `this`, which is why the code reads its only argument from [esp+4] and ends
// with ret 4. A __stdcall function with one argument produces the same code.
// INFERRED: the callee ??3@YAXPAX@Z is ::operator delete(void*).
#include <new>
#include <stddef.h>

extern "C" void __stdcall fn_00401110(void* ptr) {
    ::operator delete(ptr);
}

// INFERRED: actual ABI is cdecl, out-pointer first plus 6 value args (ret 0), not thiscall.
// INFERRED: layout of the 0x28-byte product; vtable at 0x834b20 comes from the disassembly.
struct Local_005b13d0 {
    virtual void f0();
    int pad4;
    int a8, aC, a10;
    int pad14;
    int a18, a1C, a20;
    int pad24;
};

extern "C" void* fn_006a0920(unsigned size);

extern "C" Local_005b13d0** fn_005b13d0(Local_005b13d0** out, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Local_005b13d0* p = 0;
    void* mem = fn_006a0920(0x28);
    if (mem) {
        p = (Local_005b13d0*)mem;
        // vtable store 0x834b20 implied by virtual class; INFERRED
        p->a8 = a2;
        p->aC = a3;
        p->a10 = a4;
        p->a18 = a5;
        p->a1C = a6;
        p->a20 = a7;
        *out = p;
        return out;
    }
    *out = 0;
    return out;
}

// INFERRED: layout of the static BoundProp<TextureId,1> prop_SkyRt object:
// vtable at +0x00 (0x976cb0), a heap pointer at +0x18 (0x976cc8).
struct PropSkyRtLayout {
    const void* vtable;
    char pad[0x14];
    void* heapPtr;
};

extern PropSkyRtLayout g_00976cb0;
extern const char g_0080b730[];

extern "C" void __cdecl fn_007fe1e0(void)
{
    if (g_00976cb0.heapPtr)
        operator delete(g_00976cb0.heapPtr);
    g_00976cb0.vtable = g_0080b730;
}
