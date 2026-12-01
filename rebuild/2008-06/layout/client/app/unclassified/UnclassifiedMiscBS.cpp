// INFERRED: no native headers were available for this class, so every type is a local
// layout stand-in and every unknown callee is declared as an extern "C" fn_<addr>.
#include <intrin.h>

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

struct SConn {              // boost::signals::scoped_connection, 0x14 bytes
    int  a;
    int  b;
    int  c;
    char d; char pad0[3];
    char e; char pad1[3];
};

struct InstanceLike;
struct SharedInstance {     // boost::shared_ptr<Instance> layout
    InstanceLike* p;
    int*          cnt;
};

struct ViewChunk {
    void*          vptr;       // 0x00
    long           refCount;   // 0x04
    char           chunkRest[0x28 - 8];
    char           cframe[0x30];   // 0x28, G3D::CoordinateFrame
    SConn          conn[5];    // 0x58, 0x6c, 0x80, 0x94, 0xa8
    SharedInstance inst;       // 0xbc
    int            f_c4;       // 0xc4
    char           f_c8;       // 0xc8
    char           padC8[3];
    int            f_cc;       // 0xcc
    void*          arg3;       // 0xd0
    int            f_d4;       // 0xd4
};

// INFERRED: unknown globals (vtable and signal descriptors)
extern "C" char g_00826ec4[];
extern "C" char g_00973e90[];
extern "C" char g_00973c6c[];
extern "C" char g_00973c38[];
extern "C" char g_00973f48[];

// INFERRED: slot callbacks whose addresses are bound into the slots
extern "C" void __fastcall fn_004ea5e0(void* self, int unusedEdx, void* a);
extern "C" void __fastcall fn_004e73b0(void* self, int unusedEdx, void* a);
extern "C" void __fastcall fn_004e6520(void* self, int unusedEdx, void* a);
extern "C" void __fastcall fn_004e5f10(void* self, int unusedEdx, void* a);

extern "C" int  __fastcall fn_004e8160(void* self, int unusedEdx, float a);          // Chunk::Chunk(float)
extern "C" void __fastcall fn_004782d0(void* self, int unusedEdx);                   // CoordinateFrame::CoordinateFrame
extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx);                   // zeroWeakPointers
extern "C" int  __fastcall fn_004ea720(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_004ea7c0(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_0042b680(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int  __fastcall fn_004a3340(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" void __fastcall fn_00595540(void* self, int unusedEdx, void* conn);       // scoped_connection::operator=
extern "C" void __fastcall fn_00595370(void* self, int unusedEdx);                   // connection::~connection
extern "C" void __fastcall fn_0049f710(void* self, int unusedEdx);                   // slot::~slot
extern "C" void __fastcall fn_004e7ed0(void* self, int unusedEdx, int fnPtr, void* bound); // Instance::visitChildren

struct ConnTmp {
    char buf[0x10];
    ~ConnTmp() { fn_00595370(buf, 0); }
};
struct SlotTmp {
    char buf[0x20];
    ~SlotTmp() { fn_0049f710(buf, 0); }
};
struct Bound {
    int   fn;
    void* self;
};

struct WeakRel {   // temporary shared_ptr-like returned by virtual call
    int* p;
    ~WeakRel() {
        if (p) {
            if (InterlockedDecrement((volatile long*)(p + 1)) == 0) {
                fn_0045ad90(p, 0);
                if (p) {
                    void** vt = *(void***)p;
                    typedef void (__thiscall *Dtor)(void*, int);
                    ((Dtor)vt[0])(p, 1);
                }
            }
        }
    }
};

static inline int instSub(SharedInstance* s)
{
    return s->p ? (int)((char*)s->p + 0x14) : 0;
}

extern "C" ViewChunk* __fastcall fn_004eaae0(ViewChunk* self, int unusedEdx, float arg1, SharedInstance* arg2, void* arg3)
{
    fn_004e8160(self, 0, arg1);
    self->vptr = (void*)g_00826ec4;   // INFERRED: vtable
    fn_004782d0(self->cframe, 0);

    for (int i = 0; i < 5; ++i) {
        self->conn[i].b = 0;
        self->conn[i].c = 0;
        self->conn[i].d = 0;
        self->conn[i].e = 0;
    }

    self->inst.p   = arg2->p;
    self->inst.cnt = arg2->cnt;
    if (self->inst.cnt)
        _InterlockedExchangeAdd((volatile long*)(self->inst.cnt + 1), 1);
    self->f_c4 = 0;
    self->f_c8 = 1;
    self->f_cc = 0;
    self->arg3 = arg3;
    self->f_d4 = 0;

    InterlockedIncrement(&self->refCount);

    {
        // INFERRED: result of a virtual call on a sub-object of arg3, released immediately
        WeakRel rel;
        void* obj = *(void**)((char*)arg3 + 4);
        void** vt = *(void***)obj;
        typedef void (__thiscall *Fn)(void*, void*);
        ((Fn)vt[1])(obj, &rel.p);
    }

    {
        Bound b; b.fn = (int)(void*)&fn_004ea5e0; b.self = self;
        SlotTmp slot;
        fn_004ea720(slot.buf, 0, (int)&b);
        ConnTmp c;
        fn_004a3340((void*)g_00973e90, 0, (int)c.buf, instSub(arg2), (int)slot.buf, 10);
        fn_00595540(&self->conn[0], 0, c.buf);
    }
    {
        Bound b; b.fn = (int)(void*)&fn_004e73b0; b.self = self;
        SlotTmp slot;
        fn_004ea720(slot.buf, 0, (int)&b);
        ConnTmp c;
        fn_004a3340((void*)g_00973c6c, 0, (int)c.buf, instSub(arg2), (int)slot.buf, 10);
        fn_00595540(&self->conn[1], 0, c.buf);
    }
    {
        Bound b; b.fn = (int)(void*)&fn_004e6520; b.self = self;
        SlotTmp slot;
        fn_004ea720(slot.buf, 0, (int)&b);
        ConnTmp c;
        fn_004a3340((void*)g_00973c38, 0, (int)c.buf, instSub(arg2), (int)slot.buf, 10);
        fn_00595540(&self->conn[2], 0, c.buf);
    }
    {
        Bound b; b.fn = (int)(void*)&fn_004e5f10; b.self = self;
        SlotTmp slot;
        fn_004ea7c0(slot.buf, 0, (int)&b);
        ConnTmp c;
        fn_0042b680((void*)g_00973f48, 0, (int)c.buf, instSub(arg2), (int)slot.buf, 10);
        fn_00595540(&self->conn[3], 0, c.buf);
    }

    if (arg2->p)
        fn_004e7ed0(arg2->p, 0, (int)(void*)&fn_004ea5e0, self);

    return self;
}

namespace RBX {
class Name {
public:
    // INFERRED: minimal declaration; real header not available.
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: unknown global holding the declared 'Position' name.
extern "C" const RBX::Name* g_009761b4;

extern "C" void fn_007f4310()
{
    g_009761b4 = &RBX::Name::declare("Position", 0x3ea);
}

#include <stdlib.h>

// INFERRED: the two by-value 12-byte arguments are small POD structs whose first
// dword is a constant pointer into .rdata and whose other two dwords are zero.
struct RocArgA {
    const void* p;
    int a;
    int b;
};

struct RocArgB {
    const void* p;
    int a;
    int b;
};

extern "C" char g_0059d8a0[];
extern "C" char g_00598cb0[];
extern "C" char g_00976198[];

extern "C" int __fastcall fn_0059c860(void* self, int unusedEdx,
                                      const char* name, const char* member,
                                      RocArgB b, RocArgA a, int flags);

// INFERRED: static destructor registered with atexit
extern "C" void fn_007fdd90(void);

extern "C" void fn_007f4330(void)
{
    RocArgA a = { g_0059d8a0, 0, 0 };
    RocArgB b = { g_00598cb0, 0, 0 };
    fn_0059c860(g_00976198, 0, "CFrame", "Data", b, a, 5);
    atexit(fn_007fdd90);
}

namespace G3D { class Color3; }

namespace RBX
{
    // INFERRED: a virtual base makes PartInstance pointer-to-members 12 bytes
    // {code, this-adjust, vbtable index}, matching the three-dword argument blocks.
    class PartInstanceVBase {};

    class PartInstance : public virtual PartInstanceVBase
    {
    public:
        // INFERRED: getter at 0x00598bf0, setter at 0x0059e3d0
        const G3D::Color3& getColor() const;
        void setColor3(const G3D::Color3& c); // exe name ?setColor3@PartInstance@RBX@@QAEXABVColor3@G3D@@@Z (0059e3d0)
    };
}

typedef const G3D::Color3& (RBX::PartInstance::*ColorGetter)() const;
typedef void (RBX::PartInstance::*ColorSetter)(const G3D::Color3&);

// PropDescriptor<PartInstance,Color3> constructor (thiscall)
extern "C" int __fastcall fn_0059ca00(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      ColorGetter getter, ColorSetter setter,
                                      int flags);

// INFERRED: the static prop_Color object lives at 0x0097610c
extern "C" char g_0097610c[];

// INFERRED: atexit destructor stub for prop_Color
extern "C" void fn_007fde10(void);

// INFERRED: the mangled dynamic-initializer name cannot be written in C++; using fn_<addr> convention
extern "C" void fn_007f4630(void)
{
    fn_0059ca00(g_0097610c, 0,
                "Color", "Appearance",
                &RBX::PartInstance::getColor, &RBX::PartInstance::setColor3,
                0);
    atexit(fn_007fde10);
}

// INFERRED: SignalDesc<RunService, void(float)> modeled as a struct with a thiscall constructor-like member
struct SignalDescObj {
    void init(const char* name, const char* arg);
};

// INFERRED: global SignalDesc object
extern SignalDescObj g_00976164;

// INFERRED: atexit destructor stub for the global descriptor
extern "C" void __cdecl fn_007fdfa0();

extern "C" void fn_007f4b70()
{
    // INFERRED: string literals "Touched" and "part"
    g_00976164.init("Touched", "part");
    atexit(fn_007fdfa0);
}

#include <new>

namespace RBX {
class TextureId {};

namespace Reflection {
// INFERRED: minimal layout; real header unavailable.
class PropDescriptorBase {
public:
    virtual ~PropDescriptorBase() {}
    char pad[0x18 - sizeof(void*)];
};

// INFERRED: member at offset 0x18 owns a heap pointer, freed in its destructor without nulling.
struct OwnedPtr {
    void* p;
    OwnedPtr() : p(0) {}
    ~OwnedPtr() {
        if (p)
            operator delete(p);
    }
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    OwnedPtr owned;
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
