// =============================================================================
// G3dcppMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/G3dcppMisc.cpp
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

// INFERRED: G3D/Vector2.h already defines Vector2::clamp inline, which caused C2084.
// So this file uses a minimal local layout-compatible Vector2 (float x, y) in
// namespace G3D, and defines the out-of-line member with the same mangled name.
// INFERRED: the original was built with /fp:fast (no temporary float stores), so the
// pragma below reproduces that under the given flags.

#pragma float_control(precise, off)

namespace G3D {

class Vector2 {
public:
    float x;
    float y;

    Vector2() {}
    Vector2(float _x, float _y) : x(_x), y(_y) {}

    Vector2 clamp(const Vector2& lo, const Vector2& hi) const;
};

static inline float clampf(float val, float low, float hi) {
    if (val <= low) {
        return low;
    } else if (val >= hi) {
        return hi;
    } else {
        return val;
    }
}

Vector2 Vector2::clamp(const Vector2& lo, const Vector2& hi) const {
    return Vector2(clampf(x, lo.x, hi.x), clampf(y, lo.y, hi.y));
}

}

// INFERRED: no native headers were available for this class, so every type
// below is a local stand-in and all callees use the fn_<addr> convention.

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

struct Level {
    void** vtbl;
    volatile long refCount;
};

struct LevelPtr {
    Level* p;
};

struct LevelArray {
    LevelPtr* data;
    int size;
};

struct Vec3 {
    float x, y, z;
};

// INFERRED: the target is a Mesh subclass constructor; layout reconstructed from offsets only.
struct MeshObj {
    void** vtbl;          // 0x00
    int    pad0[2];       // 0x04
    LevelArray levels;    // 0x0c
    char   pad1[0x84 - 0x14];
    int    kind;          // 0x84
};

// INFERRED: LevelBuilder layout from offsets: vtable at 0, level ref at 0x14, mode at 0x20.
struct LevelBuilderObj {
    void** vtbl;          // 0x00
    int   pad0[4];        // 0x04
    Level* level;         // 0x14
    int   pad1[2];        // 0x18
    int   mode;           // 0x20
    int   pad2[2];        // 0x24
};

// INFERRED: vtables of the derived mesh class and the derived level builder.
extern "C" void* g_00827154[];
extern "C" void* g_00827134[];

extern "C" int  fn_006a0920(int a1);
extern "C" void __fastcall fn_00548570(MeshObj* self, int unusedEdx);                       // RBX::RenderBase::Mesh::Mesh()
extern "C" Level* __fastcall fn_004dd2e0(Level* self, int unusedEdx, int primitive);        // Mesh::Level::Level(Primitive)
extern "C" void __fastcall fn_004dcbb0(LevelArray* self, int unusedEdx, LevelPtr* item);    // Array<RCP<Level>>::append
extern "C" void __fastcall fn_00500d80(LevelBuilderObj* self, int unusedEdx, LevelPtr* level, Vec3 size, int arg); // LevelBuilder ctor
extern "C" void __fastcall fn_00500d30(void* self, int unusedEdx, int purpose);             // LevelBuilder::build
extern "C" void __fastcall fn_0045ad90(Level* self, int unusedEdx);                         // zeroWeakPointers

static inline void releaseLevel(Level* l)
{
    if (l) {
        if (InterlockedDecrement(&l->refCount) == 0) {
            fn_0045ad90(l, 0);
            typedef void (__fastcall *DtorFn)(Level*, int, int);
            ((DtorFn)l->vtbl[0])(l, 0, 1);
        }
    }
}

extern "C" MeshObj* __fastcall fn_004fcfb0(MeshObj* self, int unusedEdx, const Vec3* size, int arg)
{
    fn_00548570(self, 0);
    self->vtbl = g_00827154;
    self->kind = 2;

    Level* lvl = 0;
    void* mem = (void*)fn_006a0920(0x28);
    if (mem)
        lvl = fn_004dd2e0((Level*)mem, 0, 5);

    LevelPtr tmp;
    tmp.p = lvl;
    if (lvl)
        InterlockedIncrement(&lvl->refCount);

    fn_004dcbb0(&self->levels, 0, &tmp);

    {
        Level* t = tmp.p;
        if (t) {
            releaseLevel(t);
        }
    }

    Vec3 sz = *size;
    LevelBuilderObj builder;
    fn_00500d80(&builder, 0, &self->levels.data[self->levels.size - 1], sz, arg);
    builder.vtbl = g_00827134;
    builder.mode = 6;
    fn_00500d30((char*)&builder + 4, 0, 0);

    releaseLevel(builder.level);
    return self;
}

#include <stddef.h>

// INFERRED: G3D::System declarations from the mangled callee names; the debugAssert(temp != NULL) expansion is omitted
namespace G3D {
class System {
public:
    static void* malloc(size_t n);
    static void free(void* p);
    static void memcpy(void* dst, const void* src, size_t n);
};
}

// INFERRED: flip-image-vertical helper; the callers' arg order (src, dst, width, height) comes from the disassembly
extern "C" void fn_0050ad90(const unsigned char* in, unsigned char* out, int width, int height) {
    int rowBytes = width * 4;
    unsigned char* temp = (unsigned char*)G3D::System::malloc(rowBytes);

    int half = height / 2;
    if (half > 0) {
        unsigned char* top = out;
        unsigned char* bottom = out + (height - 1) * rowBytes;
        for (int i = half; i > 0; --i) {
            G3D::System::memcpy(temp, in + (top - out), rowBytes);
            G3D::System::memcpy(top, in + (bottom - out), rowBytes);
            G3D::System::memcpy(bottom, temp, rowBytes);
            bottom -= rowBytes;
            top += rowBytes;
        }
    }
    G3D::System::free(temp);
}

// 2008-06 native rows of the reflection-signal instances of Network/Replicator.cpp inside 004b0000..004bc000
// (inactive). Verified by tests/record_native_app_unit4b0_2008.py. All headers are read-only here.
//
// The Replicator unit instantiates two signal signatures (original RTTI): void() (TSignalInstance vtable 00824b8c,
// boost::any::holder<function<void()> > vtable 00824b7c) and void(std::string, bool) (TSignalInstance 00824ba4,
// holder 00824b94; SignalDesc<Replicator, void(std::string, bool)> vtable 00824c98). Rows built here:
//   * boost::any::holder<function<Sig> >: constructor 004b1940 / 004b1dc0, type() 004b19a0 / 004b1e20,
//     clone() 004b19b0 / 004b1e30; boost::any::any(const function<Sig>&) 004b1aa0 / 004b1f20;
//   * boost::signal0 / signal2 ::connect(slot) 004b1b00 / 004b1f80;
//   * TSignalDesc<void(std::string, bool)>: TSignalInstance constructor 004b20e0, newSignalInstance 004b2150
//     (the void() pair 004b1c60 / 004b1d50 is counted by humanoid2008);
//   * SignalDescImpl<0, void()>::fire 004b5f40, SignalDescImpl<2, void(std::string, bool)>::fire 004b6040 and the
//     signal2 slot_call_iterator caller 004b4fb0.
#include "reflection/signal.h"
#include <boost/any.hpp>
#include <boost/function.hpp>
#include <string>

template class boost::any::holder<boost::function<void()> >;
template class boost::any::holder<boost::function<void(std::string, bool)> >;
template class RBX::Reflection::TSignalDesc<void()>;
template class RBX::Reflection::TSignalDesc<void(std::string, bool)>;
template class RBX::Reflection::SignalDescImpl<0, void()>;
template class RBX::Reflection::SignalDescImpl<2, void(std::string, bool)>;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::function2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,std::allocator<void> >;
template class boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool),std::allocator<void> >;
template class boost::signal0<void,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(void),std::allocator<void> > >;
template class boost::signal2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool),std::allocator<void> > >;
