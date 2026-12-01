#include <intrin.h>

// INFERRED: layout from disassembly offsets only; no native header found.
extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // PartChunk::~PartChunk

struct ScopedConn {
    char pad[0x14];
    ~ScopedConn() { fn_005954b0(this, 0); }
};

// INFERRED: boost sp_counted_base (use count +4, weak count +8, vtbl[1]=dispose, vtbl[2]=destroy)
struct CountedBase {
    virtual void unused() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use;
    long weak;
};

struct SpPtr {
    void* px;
    CountedBase* pn;
    ~SpPtr() {
        if (pn && _InterlockedDecrement(&pn->use) == 0) {
            pn->dispose();
            if (_InterlockedDecrement(&pn->weak) == 0)
                pn->destroy();
        }
    }
};

struct PartChunkBase {
    virtual ~PartChunkBase() { fn_004e8250(this, 0); }
    char pad[0xdc - 4];
};

struct PartChunkDerived : PartChunkBase {
    SpPtr ptr;        // +0xdc
    ScopedConn connA; // +0xe0
    ScopedConn connB; // +0xf4
    virtual ~PartChunkDerived() {}
};

// Target body is the destructor above (vtable 0x826ef8); this extern "C" entry
// forwards for the fn_ naming convention.
extern "C" void __fastcall fn_004e8550(PartChunkDerived* self, int unusedEdx)
{
    self->~PartChunkDerived();
}

// INFERRED: layout from the disassembly. Only the touched offsets are modeled.
struct SpCountedBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long useCount;
    long weakCount;
};

struct ViewNewDerived {
    void* vtbl;
    char pad0[0xdc - 4];
    SpCountedBase* pn;
    char connB[0x14];
    char connA[0x14];
};

extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // boost::signals::scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // RBX::ViewNew::PartChunk::~PartChunk
extern "C" char g_00826f2c[]; // INFERRED: derived-class vtable

extern "C" void __fastcall fn_004e85f0(ViewNewDerived* self, int unusedEdx)
{
    // INFERRED: SEH unwind (states 2..0) comes from member dtors in the original; modeled as plain calls.
    self->vtbl = g_00826f2c;
    fn_005954b0(self->connA, 0);
    fn_005954b0(self->connB, 0);

    SpCountedBase* p = self->pn;
    if (p) {
        if (_InterlockedDecrement(&p->useCount) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weakCount) == 0)
                p->destroy();
        }
    }
    fn_004e8250(self, 0);
}

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);
// INFERRED: vtable of the G3D-style array type
extern "C" char g_00826c1c[];

// INFERRED: G3D-style array member (vtable, size, data, capacity) passed by value
struct Arr {
    void* vt;
    int a;
    void* data;
    int cap;
    ~Arr() { vt = g_00826c1c; fn_004d7e30(this, 0); }
};

struct Obj {
    int first;
    int f4;
    Arr arr;
    int f18;
    Obj(int a1, Arr src, int a6, int a7);
};

Obj::Obj(int a1, Arr src, int a6, int a7)
{
    f4 = 0;
    arr.vt = g_00826c1c;
    arr.a = 0;
    arr.cap = 10;
    arr.data = fn_00508580(0x28, 0x10);
    fn_00508a30(arr.data, 0, arr.cap * 4);
    f4 = a1;
    if (&arr != &src) {
        fn_004d7e30(&arr, 0);
        fn_004e7880(&arr, 0, (int)&src);
    }
    first = a6;
    f18 = a7;
}

#include <stddef.h>

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);

// INFERRED: the unknown global at 0x826bfc is the vtable of the array-like sub-object.
extern "C" char g_00826bfc[];

// INFERRED: the 16-byte by-value argument (args 2..5) is a small array-like
// object with a vtable pointer, a count, a data pointer and a capacity.
struct SubArr {
    void* vtbl;
    int count;
    void* data;
    int capacity;

    // INFERRED: destructor resets the vtable and releases storage via fn_004d7e30.
    ~SubArr()
    {
        vtbl = (void*)g_00826bfc;
        fn_004d7e30(this, 0);
    }
};

// INFERRED: owner object layout from the offsets used in the constructor.
struct Owner {
    int v0;           // +0x00
    int v4;           // +0x04
    SubArr arr;       // +0x08 .. +0x17
    int v18;          // +0x18
};

extern "C" Owner* __fastcall fn_004e8a00(Owner* self, int unusedEdx,
                                         int arg1, SubArr src,
                                         int arg6, int arg7)
{
    self->v4 = 0;
    self->arr.vtbl = (void*)g_00826bfc;
    self->arr.capacity = 10;
    self->arr.count = 0;
    self->arr.data = G3D::System::alignedMalloc(0x28, 0x10);
    G3D::System::memset(self->arr.data, 0, self->arr.capacity * 4);
    self->v4 = arg1;
    if (&self->arr != &src) {
        fn_004d7e30(&self->arr, 0);
        fn_004e7880(&self->arr, 0, (int)&src);
    }
    self->v0 = arg6;
    self->v18 = arg7;
    return self;
}

// INFERRED: layouts reconstructed from the disassembly only; no headers were provided.
struct SpCounted {
    virtual void dispose();
    virtual void destroy();
    long use;
    long weak;
};

struct SharedCount {
    SpCounted* pi;
};

struct SlotImpl {
    char pad[0x1c];
    struct SlotData* data;
};

struct SlotData {
    int unk0;
    int unk4;
    int unk8; // non-zero when the slot is still valid
};

struct Slot {
    SlotImpl* impl; // [0]
    int unk4;
    char function[1]; // +8: the boost::function held by the slot
};

struct Connection {
    int unk0;
    void* weakPtr; // +4
    void* weakCnt; // +8
    bool blocked;  // +0xc
};

struct AnyHolder {
    virtual void destroyDeleting(int flags);
};

struct SignalOwner {
    void* impl; // [0]
};

// Callees (INFERRED conventions; see notes)
// INFERRED: 0x6a0920 is called as "push 4 ... add esp,4", i.e. cdecl operator new(4).
extern "C" void* fn_006a0920(unsigned size);
extern "C" void __fastcall fn_0042a800(SharedCount* self, int unusedEdx, int* p);
extern "C" void fn_0047d410(SharedCount* sp, int* p, int* q);
extern "C" void __fastcall fn_004b1aa0(void* self, int unusedEdx, const void* fn);
extern "C" void __fastcall fn_004915b0(Slot* self, int unusedEdx, void* sretSharedPtr);
extern "C" Connection* __fastcall fn_0056a900(void* self, int unusedEdx, Connection* ret, void* slotData, void* any, void* group);

extern "C" Connection* __fastcall fn_004e8e70(SignalOwner* self, int unusedEdx,
                                              Connection* ret, int* value,
                                              Slot* slot, int unusedArg4)
{
    SlotData* sd = slot->impl->data;
    if (sd == 0 || sd->unk8 == 0) {
        ret->weakPtr = 0;
        ret->weakCnt = 0;
        ret->blocked = false;
        return ret;
    }

    int* p = (int*)fn_006a0920(4);
    if (p)
        *p = *value;

    SharedCount sc;
    fn_0042a800(&sc, 0, p);
    SharedCount tmp;
    fn_0047d410(&tmp, p, p);

    struct { void* a; void* b; } anyStore;
    fn_004b1aa0(&anyStore, 0, slot->function);

    struct { void* p; void* c; } dataPtr;
    fn_004915b0(slot, 0, &dataPtr);

    char group[8];
    Connection* r = fn_0056a900(self->impl, 0, ret, dataPtr.p, &anyStore, group);

    AnyHolder* h = (AnyHolder*)anyStore.a;
    if (h)
        h->destroyDeleting(1);

    SpCounted* pi = sc.pi;
    if (pi) {
        if (_InterlockedDecrement(&pi->use) == 0) {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak) == 0)
                pi->destroy();
        }
    }
    return r;
}
