#include <math.h>

namespace G3D { class CoordinateFrame; }
namespace RBX {
class Math {
public:
    static void getHeadingElevation(const G3D::CoordinateFrame& cf, float& heading, float& elevation);
};
}

// INFERRED: layout from offsets only; object type unknown.
struct CamLike {
    char pad0[0x174];
    char frame[0x24];   // CoordinateFrame at +0x174
    float pos[3];       // +0x198
    char pad1[0x1c8 - 0x1a4];
    float focus[3];     // +0x1c8
};

extern "C" void __fastcall fn_005cc0c0(CamLike* self, int unusedEdx, float* heading, float* elevation, float* outDistance)
{
    RBX::Math::getHeadingElevation(*(const G3D::CoordinateFrame*)self->frame, *heading, *elevation);
    float dx = self->pos[0] - self->focus[0];
    float dy = self->pos[1] - self->focus[1];
    float dz = self->pos[2] - self->focus[2];
    *outDistance = (float)sqrt((double)(dx * dx + dy * dy + dz * dz));
}

extern "C" char g_0083a5d8[];   // INFERRED: unnamed global at 0x0083a5d8 in the original
extern "C" char g_0083a5e8[];   // INFERRED: unnamed global at 0x0083a5e8 in the original
extern "C" char g_0083a5f8[];   // INFERRED: unnamed global at 0x0083a5f8 in the original
extern "C" char g_0083a608[];   // INFERRED: unnamed global at 0x0083a608 in the original
extern "C" char g_0083a618[];   // INFERRED: unnamed global at 0x0083a618 in the original
extern "C" char g_0083a628[];   // INFERRED: unnamed global at 0x0083a628 in the original
extern "C" char g_0083a638[];   // INFERRED: unnamed global at 0x0083a638 in the original
extern "C" char g_0083a640[];   // INFERRED: unnamed global at 0x0083a640 in the original
extern "C" char g_0083a648[];   // INFERRED: unnamed global at 0x0083a648 in the original
extern "C" char g_0083a654[];   // INFERRED: unnamed global at 0x0083a654 in the original
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Local_005cdbf0_Control {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    volatile long strong;
    volatile long weak;
};

struct Local_005cdbf0_Shared {
    void* object;
    Local_005cdbf0_Control* volatile control;
    __forceinline ~Local_005cdbf0_Shared()
    {
        Local_005cdbf0_Control* p = control;
        if (p) {
            if (_InterlockedDecrement(&p->strong) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak) == 0)
                    p->destroy();
            }
        }
    }
};

struct Local_005cdbf0_Member {
    char pad[0xac];
    void Destroy();   // INFERRED: thiscall helper corresponding to fn_005107a0
};

struct Local_005cdbf0_Base {
    volatile unsigned long table0;
    char pad04[0x0c];
    volatile unsigned long table10;
    volatile unsigned long table14;
    char pad18[8];
    volatile unsigned long table20;
    volatile unsigned long table24;
    char pad28[0x1c];
    volatile unsigned long table44;
    char pad48[0x1c];
    volatile unsigned long table64;
    char pad68[0x1c];
    volatile unsigned long table84;
    char pad88[0x1c];
    volatile unsigned long tableA4;
    char padA8[0x1c];
    volatile unsigned long tableC4;
    char padC8[0x68];
    int Destroy();   // INFERRED: thiscall helper corresponding to fn_005cc120
};

struct Local_005cdbf0 {
    Local_005cdbf0_Base base;
    Local_005cdbf0_Member member;
    Local_005cdbf0_Shared shared;
};

__forceinline void Local_005cdbf0_body(Local_005cdbf0* self)
{
    self->base.table0 = (unsigned long)&g_0083a654;
    self->base.table10 = (unsigned long)&g_0083a648;
    self->base.table14 = (unsigned long)&g_0083a640;
    self->base.table20 = (unsigned long)&g_0083a638;
    self->base.table24 = (unsigned long)&g_0083a628;
    self->base.table44 = (unsigned long)&g_0083a618;
    self->base.table64 = (unsigned long)&g_0083a608;
    self->base.table84 = (unsigned long)&g_0083a5f8;
    self->base.tableA4 = (unsigned long)&g_0083a5e8;
    self->base.tableC4 = (unsigned long)&g_0083a5d8;
    Local_005cdbf0_Control* p = self->shared.control;
    if (p) {
        if (_InterlockedDecrement(&p->strong) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weak) == 0)
                p->destroy();
        }
    }
    self->member.Destroy();
    volatile int sink = self->base.Destroy();
    (void)sink;
}

extern "C" void __fastcall fn_005cdbf0(Local_005cdbf0* self, int unusedEdx)
{
    Local_005cdbf0_body(self);
}

extern "C" char g_0084b2f0[];   // INFERRED: unnamed global at 0x0084b2f0 in the original
extern "C" char g_0084b2f8[];   // INFERRED: unnamed global at 0x0084b2f8 in the original
#include <new>

extern "C" int __cdecl fn_00583f40();
extern "C" int __cdecl fn_005fe7f0();
extern "C" void __cdecl fn_006a067a(void *);

// INFERRED: local types, real class names unknown
struct Local_0064e390_Owner
{
    void *p;
    ~Local_0064e390_Owner()
    {
        if (p)
            fn_006a067a(p);
    }
    void *release()
    {
        void *q = p;
        p = 0;
        return q;
    }
};

extern "C" Local_0064e390_Owner __cdecl fn_0064e220(int, int, int);

struct Local_0064e390_Base;
extern "C" void __fastcall fn_0056c650(Local_0064e390_Base *self, int unusedEdx, int, int, int, int, int);

struct Local_0064e390_Base
{
    unsigned long words[7];
    Local_0064e390_Base(int a, int b, int f)
    {
        int first = fn_00583f40();
        int second = fn_005fe7f0();
        fn_0056c650(this, 0, second, first, a, b, f);
    }
    ~Local_0064e390_Base();
};

struct Local_0064e390_S : Local_0064e390_Base
{
    void *value;
    // INFERRED: class-specific placement new without null check
    static void *operator new(unsigned int, void *p) { return p; }
    Local_0064e390_S(int a, int b, int c, int d, int e, int f)
        : Local_0064e390_Base(a, b, f)
    {
        words[0] = ((int)&g_0084b2f8);
        words[6] = ((int)&g_0084b2f0);
        value = fn_0064e220(c, d, e).release();
    }
};

extern "C" Local_0064e390_S * __fastcall fn_0064e390(Local_0064e390_S *self, int unusedEdx,
                                                     int a, int b, int c, int d, int e, int f)
{
    return new (self) Local_0064e390_S(a, b, c, d, e, f);
}

#include <stdlib.h>

// The disassembly calls this through an import slot ([0x802890]).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked (SECURE_SCL) tree const_iterator = { container*, node* }.
struct TreeIter {
    void* cont;
    char* ptr;
};

// INFERRED: destination output iterator passed and returned by value (two words).
struct DestIter {
    int a;
    int b;
};

extern "C" int __fastcall fn_00587710(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: _Tree::const_iterator::_Inc, __thiscall on the iterator
extern "C" void __fastcall fn_005b7250(void* self, int unusedEdx);

// INFERRED: checked std::copy / _Copy_opt over a map<InstanceHandle,int> range
// into an insert-style output iterator; returns the output pointer in eax.
extern "C" DestIter* fn_00588240(DestIter* out, TreeIter first, TreeIter last, DestIter dest)
{
    TreeIter it = first;
    for (;;) {
        if (!it.cont || it.cont != last.cont)
            _invalid_parameter_noinfo();
        if (it.ptr == last.ptr)
            break;
        if (!it.cont)
            _invalid_parameter_noinfo();
        char* head = *(char**)it.cont;
        if (it.ptr == *(char**)(head + 0x18))
            _invalid_parameter_noinfo();

        void* valp = it.ptr + 0xc;
        fn_00587710(&dest.b, 0, 0, (int)&dest.a, (int)&valp, 0);
        fn_005b7250(&it, 0);
    }
    out->a = dest.a;
    out->b = dest.b;
    return out;
}

// INFERRED: arg6 is a by-value ownership-transfer object (copy steals the
// pointer). The SEH frame and the zeroing of the incoming arg slot suggest it.
struct MoveArg {
    int p;
    MoveArg(const MoveArg& o) : p(o.p) { const_cast<MoveArg&>(o).p = 0; }
    ~MoveArg() {}
};

// INFERRED: 8-byte by-value argument to the base ctor ({0, stolen arg6}).
struct BaseArg {
    int a;
    int b;
    BaseArg(MoveArg& s) : a(0), b(s.p) { s.p = 0; }
    ~BaseArg() {}
};

// INFERRED: 8-byte by-value argument to classDescriptor (arg1, arg2) with a
// non-trivial destructor, which accounts for the second EH state.
struct PairArg {
    int a;
    int b;
    PairArg(int x, int y) : a(x), b(y) {}
    ~PairArg() {}
};

// INFERRED: the property descriptor is a plain object here. Its vptr is at +0
// and the owned getter/setter functor pointer is at +0x18.
struct SkinBrickColorDescriptor {
    void* vptr;
    char  base[0x14];
    void* functor;   // +0x18
};

// INFERRED: the functor is a 0x18-byte object. +0 vptr, +4 owner, +8 arg3,
// +0x10 arg4, +0x14 arg5. +0xC is left uninitialized by the original.
struct FunctorObj {
    void* vptr;
    SkinBrickColorDescriptor* owner;
    int   a3;
    int   pad;
    int   a4;
    int   a5;
};

extern "C" char g_0083c520[]; // vtable of the descriptor
extern "C" char g_0083c494[]; // vtable of the functor

// INFERRED: throw(...) keeps these callees "may throw" under /EHsc so the
// SEH frame is emitted as in the original.
extern "C" int fn_006a0920(int a1) throw(...);
// INFERRED: classDescriptor static is stdcall (callee pops its two args).
extern "C" void* __stdcall fn_005d4cb0(PairArg a) throw(...);
// INFERRED: base TypedPropertyDescriptor ctor, thiscall, class descriptor plus a by-value arg.
extern "C" void* __fastcall fn_0048b180(void* self, int unusedEdx, void* classDesc, BaseArg arg) throw(...);

extern "C" SkinBrickColorDescriptor* __fastcall fn_005d4ec0(SkinBrickColorDescriptor* self, int unusedEdx,
                                                            int a1, int a2, int a3, int a4, int a5, MoveArg a6)
{
    fn_0048b180(self, 0, fn_005d4cb0(PairArg(a1, a2)), BaseArg(a6));
    self->vptr = g_0083c520;

    FunctorObj* f = (FunctorObj*)fn_006a0920(sizeof(FunctorObj));
    FunctorObj* n;
    if (f) {
        f->vptr = g_0083c494;
        f->owner = self;
        f->a3 = a3;
        f->a4 = a4;
        f->a5 = a5;
        n = f;
    } else {
        n = 0;
    }

    void* old = self->functor;
    if (n != old && old)
        operator delete(old);
    self->functor = n;
    return self;
}

#include <string>

extern "C" void __fastcall fn_005d3bc0(void* self);

// INFERRED: base dtor is fn_005d3bc0 (FactoryProduct<Hole,Feature,...>), string member at +0x134
struct Local_005d5690_Base {
    char pad[0x134];
    __forceinline ~Local_005d5690_Base() { fn_005d3bc0(this); }
};

struct Local_005d5690 : Local_005d5690_Base {
    std::string s;
    __forceinline ~Local_005d5690() {}
};

extern "C" void __fastcall fn_005d5690(Local_005d5690* self, int unusedEdx)
{
    self->~Local_005d5690();
}

// INFERRED: BoundProp<BrickColor,1> modelled minimally; member at +0x18 is a heap pointer, vtable at +0.
struct PropBase {
    virtual ~PropBase() {}
};

struct HeapHolder {
    char* p;
    ~HeapHolder() throw() {
        if (p)
            ::operator delete(p);
    }
};

struct BoundPropModel : PropBase {
    int pad[5];
    HeapHolder heapMember;
    virtual ~BoundPropModel() throw() {}
};

extern BoundPropModel g_prop_RightArmColor;

extern "C" void __cdecl fn_007ff100(void)
{
    g_prop_RightArmColor.~BoundPropModel();
}

// INFERRED: minimal stand-ins; real headers not available.

namespace RBX {
struct TextureId {};
namespace Reflection {
    struct DescriptorBase {
        virtual ~DescriptorBase() {}
        virtual void f1() {}
    };
    struct StringHolder : DescriptorBase {
        char pad[0x14];
        void* buffer; // INFERRED: offset 0x18
        StringHolder() : buffer(0) {}
        virtual ~StringHolder() {
            if (buffer)
                operator delete(buffer);
        }
    };
    template<class T, int N>
    struct BoundProp : StringHolder {
        BoundProp() {}
        virtual ~BoundProp() {}
    };
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// 2008-06 native RBX::CleanStage recovery, addresses 0064a420 / 0064a460 / 0064a510 (inactive draft).
// Statement order from the byte-exact analogs src/2008-06/0064a420.cpp, 0064a460.cpp, 0064a510.cpp.
// The 2008 bodies have no rbx_static_cast assertion, so the downstream stage is reached with a plain
// static_cast<IWorldStage*> rather than the donor IWorldStage::getDownstreamWS() inline.
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	// 0064a420
	void CleanStage::sub_0064a420(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
	}

	// 0064a460
	void CleanStage::sub_0064a460(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		}
	}

	// 0064a510
	void CleanStage::sub_0064a510(Edge* e)
	{
		if (e->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}
