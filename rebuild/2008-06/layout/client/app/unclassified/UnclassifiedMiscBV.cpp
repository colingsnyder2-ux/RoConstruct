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

// INFERRED: object = {int a; int b; Table t (vptr,count,data,cap); int c}; ctor takes a Table by value (4 dwords) + 3 ints.
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);


struct Table {
    virtual ~Table() {}
    int count;
    void* data;
    int cap;
};

struct Obj {
    int a;
    int b;
    Table t;
    int c;
    Obj(Table src, int x, int y, int z, int w);
};

Obj::Obj(Table src, int x, int y, int z, int w)
{
    b = 0;
    t.count = 0;
    t.cap = 10;
    t.data = G3D::System::alignedMalloc(0x28, 0x10);
    G3D::System::memset(t.data, 0, t.cap * 4);
    b = src.count;
    if (&t != &src) {
        fn_004d7e30(&t, 0);
        fn_004e7880(&t, 0, (int)&src);
    }
    a = z;
    c = w;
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

extern "C" int __fastcall fn_004e7810(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e87c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7dc0(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508530(unsigned n);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int n);

// INFERRED: vtable of G3D Array<int>; unknown global, address-taken
extern "C" char g_00826bf4[];

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; 16-byte Array<int> value copied via fn_004e7810
struct Arr {
    void* vt;
    int d[3];
    Arr(const Arr& o) {
        vt = (void*)g_00826bf4;
        fn_004e7810(this, 0, (int)&o);
    }
};

struct Node {
    unsigned hash;
    unsigned key;
    Arr value;
    Node* next;
};

struct Tbl {
    int pad;
    int size;
    Node** bucket;
    unsigned numBuckets;
    void set(const unsigned* key, const Arr& value);
};

extern "C" void __fastcall fn_004e9070(Tbl* self, int unusedEdx, const unsigned* key, const Arr* value) {
    self->set(key, *value);
}

void Tbl::set(const unsigned* key, const Arr& value) {
    unsigned h = *key;
    unsigned b = h % numBuckets;
    Node* n = bucket[b];
    if (!n) {
        Node* m = (Node*)fn_00508530(0x1c);
        Node* r = 0;
        if (m) {
            Arr tmp(value);
            r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, 0);
        }
        bucket[b] = r;
        ++size;
        return;
    }
    int count = 1;
    bool conflict = true;
    while (n) {
        conflict = conflict && n->hash == h;
        if (h == n->hash && n->key == h) {
            Arr* v = &n->value;
            if (v != &value) {
                fn_004d7dc0(v, 0);
                fn_004e7810(v, 0, (int)&value);
            }
            return;
        }
        n = n->next;
        ++count;
    }
    if (!conflict && count > 5 && numBuckets < (unsigned)(size * 4)) {
        fn_004e5e10(this, 0, numBuckets * 2 + 1);
    }
    b = h % numBuckets;
    Node* m = (Node*)fn_00508530(0x1c);
    Node* r = 0;
    if (m) {
        Arr tmp(value);
        r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, (int)bucket[b]);
    }
    bucket[b] = r;
    ++size;
}

// INFERRED: partial draft. The disassembly was truncated at 0x4da584, so the tail after the '.raw' append is guessed.
#include <string>

// INFERRED: ContentId = string followed by a Name pointer at +0x1c.
struct ContentIdLike : std::string {
    const void* name;
};

struct SkyFace {
    std::string path;
    const void* name;
};

struct ServiceProviderLike;
struct ContentProviderLike;
struct SkyOwner {
    char pad[0x14];
    ServiceProviderLike* serviceProvider; // +0x14
};

extern "C" int __fastcall fn_004b3870(void* self, int unusedEdx);
extern "C" const void* fn_00554270();                 // Name::getNullName
extern "C" ContentIdLike* fn_0055bd80(ContentIdLike* out, const char* s); // ContentId::fromAssets
extern "C" ContentProviderLike* __fastcall fn_0041eea0(ServiceProviderLike* sp, int unusedEdx); // create<ContentProvider>
extern "C" std::string* __fastcall fn_00561e30(ContentProviderLike* cp, int unusedEdx, std::string* out, const SkyFace* id); // getFile
extern "C" int fn_0050edb0(const std::string& path); // GImage::resolveFormat
extern "C" void fn_0055d0b0(std::string* out, const char* s); // LDraw2Lua::resolveMapPath

static const char* const kFormatExt[8] = { ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw" }; // INFERRED

static ContentProviderLike* getCP(SkyOwner* self)
{
    return self->serviceProvider ? fn_0041eea0(self->serviceProvider, 0) : 0;
}

extern "C" void __fastcall fn_004d9e00(SkyOwner* self, int unusedEdx, int arg1)
{
    std::string files[6];
    char* sky = 0;
    if (self->serviceProvider)
        sky = (char*)(size_t)fn_004b3870(self->serviceProvider, 0);

    SkyFace faces[6];
    for (int i = 0; i < 6; ++i)
        faces[i].name = fn_00554270();

    static const char* const names[6] = {
        "Sky\\null_plainsky512_up.jpg", "Sky\\null_plainsky512_lf.jpg",
        "Sky\\null_plainsky512_rt.jpg", "Sky\\null_plainsky512_bk.jpg",
        "Sky\\null_plainsky512_ft.jpg", "Sky\\null_plainsky512_dn.jpg"
    };
    static const int offs[6] = { 0x130, 0x150, 0x170, 0x190, 0x1b0, 0x1d0 };

    char* skyObj = sky ? *(char**)(sky + 0x2d4) : 0;
    if (!skyObj) {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike tmp;
            ContentIdLike* c = fn_0055bd80(&tmp, names[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike* c = (ContentIdLike*)(skyObj + offs[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    }

    // INFERRED: order of getFile calls follows the disassembly (dn, bk... pairs by face).
    static const int order[6] = { 5, 3, 1, 2, 4, 0 };
    for (int i = 0; i < 6; ++i) {
        SkyFace id = faces[order[i]];
        std::string tmp;
        files[i] = *fn_00561e30(getCP(self), 0, &tmp, &id);
    }

    std::string dir, base;
    // Ogre::StringUtil::splitFilename(files[0], dir, base) is an rgmain import; omitted here.
    if (dir.find(".raw", 0, 1) == std::string::npos) {
        int fmt = fn_0050edb0(files[0]);
        std::string ext;
        if (fmt >= 0 && fmt < 8)
            ext = std::string(".raw") + kFormatExt[fmt];
        else
            ext = ".raw";
        // INFERRED: remaining tail (map path resolution) not visible in the truncated disassembly.
        static const int rorder[6] = { 4, 5, 3, 2, 0, 1 };
        for (int i = 0; i < 6; ++i) {
            std::string tmp;
            fn_0055d0b0(&tmp, names[rorder[i]]);
            files[i] = tmp;
        }
    }
}
