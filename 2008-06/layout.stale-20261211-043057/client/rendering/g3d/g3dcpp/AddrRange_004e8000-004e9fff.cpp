// INFERRED: the by-value 16-byte argument and the embedded member at +8 are the same
// container type (vptr, count, buffer, capacity). Its real name is unknown.
struct Table16 {
    void* vptr;
    int   count;
    void* buffer;
    int   capacity;
};

// INFERRED: the owning class is unknown. Layout is taken from the disassembly.
struct Obj {
    int     field0;   // +0x00
    int     field4;   // +0x04
    Table16 table;    // +0x08
    int     field18;  // +0x18
};

extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);          // G3D::System::alignedMalloc
extern "C" void  __cdecl fn_00508a30(void* p, int value, unsigned count);     // G3D::System::memset
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);

// INFERRED: vtable of the table type (unknown global at the original address 0x826c0c).
extern "C" char g_00826c0c[];

extern "C" Obj* __fastcall fn_004e8940(Obj* self, int unusedEdx, int arg1, Table16 src, int arg6, int arg7)
{
    self->field4 = 0;
    self->table.vptr = (void*)g_00826c0c;
    self->table.capacity = 10;
    self->table.count = 0;
    self->table.buffer = fn_00508580(0x28, 0x10);
    fn_00508a30(self->table.buffer, 0, (unsigned)self->table.capacity * 4);

    self->field4 = arg1;
    if (&self->table != &src) {
        fn_004d7e30(&self->table, 0);
        fn_004e7880(&self->table, 0, (int)&src);
    }
    self->field0 = arg6;
    self->field18 = arg7;

    src.vptr = (void*)g_00826c0c;
    fn_004d7e30(&src, 0);
    return self;
}

#include <intrin.h>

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

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; layouts taken from the disassembly.

extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" char g_00826bfc[]; // Array<int> vtable

// INFERRED: Array<int> as a 16-byte value (vtable + 3 dwords) copied via fn_004e7880
struct Val {
    void* vt;
    int a, b, c;
    Val(const Val& o) { vt = (void*)g_00826bfc; fn_004e7880(this, 0, (int)&o); }
};

struct Node {
    unsigned hash;   // +0
    unsigned key;    // +4
    Val value;       // +8
    Node* next;      // +0x18
};

extern "C" int __fastcall fn_004e8a00(void* self, int unusedEdx, unsigned key, Val v, unsigned hash, Node* next);

// INFERRED: exe ?malloc@System@G3D@@SAPAXI@Z: System is a class with static members
namespace G3D { class System { public: static void* malloc(unsigned n); }; }

struct EdgeTable {
    int unk0;
    int count;         // +4
    Node** bucket;     // +8
    unsigned nBuckets; // +0xc
    void resize(int n);
    void set(const unsigned& key, const Val& value);
};

void EdgeTable::set(const unsigned& key, const Val& value)
{
    unsigned hash = key;
    unsigned idx = hash % nBuckets;
    Node* n = bucket[idx];
    if (!n) {
        Node* nn = (Node*)G3D::System::malloc(0x1c);
        if (nn) {
            fn_004e8a00(nn, 0, key, value, hash, 0);
            bucket[idx] = nn;
        } else {
            bucket[idx] = 0;
        }
        ++count;
        return;
    }
    int len = 1;
    bool found = true;
    for (;;) {
        found = found && hash == n->hash;
        if (hash == n->hash && n->key == hash) {
            Val* v = &n->value;
            if ((const Val*)v != &value) {
                fn_004d7e30(v, 0);
                fn_004e7880(v, 0, (int)&value);
            }
            return;
        }
        n = n->next;
        ++len;
        if (!n) break;
    }
    if (!found && len > 5 && (int)nBuckets < count * 20) {
        resize(nBuckets * 2 + 1);
    }
    idx = hash % nBuckets;
    Node* nn = (Node*)G3D::System::malloc(0x1c);
    if (nn) {
        fn_004e8a00(nn, 0, key, value, hash, bucket[idx]);
    }
    bucket[idx] = nn;
    ++count;
}

// INFERRED: object layout: [0]=vptr/flag, [8..0x18) = 16-byte payload. Callee takes only a pointer to the first stack args.
struct Fn4e9fa0Obj {
    const void* vptr;
    int pad4;
    int v[4];
};

// INFERRED: unknown global/vtable at the stored address
extern "C" char g_00826f5c[];

extern "C" int fn_0060a2f0(int* out);

extern "C" Fn4e9fa0Obj* __fastcall fn_004e9fa0(Fn4e9fa0Obj* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5)
{
    int buf[4];
    buf[0] = a1; buf[1] = a2; buf[2] = a3; buf[3] = a4;
    self->vptr = 0;
    if ((char)fn_0060a2f0(buf) != 0) {
        self->vptr = 0;
        return self;
    }
    int* p = self->v;
    if (p) {
        p[0] = buf[0];
        p[1] = buf[1];
        p[2] = buf[2];
        p[3] = buf[3];
    }
    self->vptr = g_00826f5c;
    return self;
}
