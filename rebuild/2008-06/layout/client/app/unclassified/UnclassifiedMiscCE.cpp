// INFERRED: this is std::vector<Ogre::Vector3>::resize(size_type, Vector3) (checked-iterator layout).
// The three trailing stack dwords are a by-value 12-byte Vector3.
struct Vector3Local {
    float x, y, z;
};

struct Vec3Iter {
    void* cont;
    Vector3Local* ptr;
};

struct Vec3Vector {
    void* cont;              // +0x00 (checked iterator container / proxy)
    int pad[2];              // +0x04, +0x08
    Vector3Local* first;     // +0x0c
    Vector3Local* last;      // +0x10
    Vector3Local* end;       // +0x14
};

extern "C" int __fastcall fn_0067fa80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" void __fastcall fn_004ddbc0(void* self, int unusedEdx, void* cont, Vector3Local* where,
                                        unsigned count, const Vector3Local* val);

extern "C" void __fastcall fn_0067fc70(Vec3Vector* self, int unusedEdx, unsigned newSize, Vector3Local val)
{
    unsigned size = (unsigned)(self->last - self->first);
    if (newSize > size) {
        fn_004ddbc0(self, 0, self->cont, self->last, newSize - size, &val);
    } else if (newSize < size) {
        Vec3Iter first;
        first.cont = self->cont;
        first.ptr = self->first + newSize;
        int ret[2];
        fn_0067fa80(self, 0, (int)&ret, (int)first.cont, (int)first.ptr, (int)self->cont, (int)self->last);
    }
}

// INFERRED: partial draft. The disassembly is truncated at 0x68065b, so this covers
// only the constructor prologue and the first part of the body. It is unverified.
// INFERRED: the Ogre headers are not on the include path (OgreTexture.h failed to
// open). The Ogre pointer types are therefore local 12-byte opaque stand-ins.
// INFERRED: the target looks like a sky-object constructor (vtable 0x84e56c).
#include <string>

extern "C" int fn_006a0920(int a1);

// INFERRED: Ogre::TexturePtr and Ogre::MaterialPtr are 12 bytes each (stride 0xc in the binary).
struct OgrePtr12 { void* vtbl; void* pRep; int* pUseCount; };

struct SkyList { void* head; int a, b, c; }; // INFERRED: 0x14-byte list header at +0x88 and +0xa0

struct SkyObj {
    void* vtbl;                 // +0x00
    OgrePtr12 tex0;             // +0x04, sun.jpg
    OgrePtr12 tex1;             // +0x10, moon.jpg
    OgrePtr12 tex2;             // +0x1c
    OgrePtr12 tex3;             // +0x28, sun-rays.jpg
    char pad0[0x54 - 0x34];
    OgrePtr12 matl0;            // +0x54 sunMatl
    OgrePtr12 matl1;            // +0x60 sunRaysMatl
    OgrePtr12 matl2;            // +0x6c moonMatl
    OgrePtr12 matl3;            // +0x78
    bool flag84;                // +0x84
    char pad1[3];
    SkyList listA;              // +0x88
    SkyList listB;              // +0xa0
    bool flagB8;                // +0xb8
};

extern "C" SkyObj* __fastcall fn_0067fd60(SkyObj* self, int unusedEdx, int ctx, bool flag, void* sm)
{
    // INFERRED: the three stack args are (ctx, flag, scene manager); their types are guesses.
    // The Ogre pointer ctors (TexturePtr/MaterialPtr default ctors) are not callable without headers.
    self->flag84 = false;

    SkyList* l = &self->listA;
    void* n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    l = &self->listB;
    n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    self->flagB8 = flag;
    // INFERRED: the remainder (moon.jpg/sun.jpg/sun-rays.jpg loads, the sunMatl/sunRaysMatl/
    // moonMatl materials, the billboard sets and the skyNode/sunNode scene nodes) is unrecovered.
    return self;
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

#include <vector>
#include <algorithm>

namespace RBX {
    class Name {
    public:
        static int __cdecl compare(Name& a, Name& b);
    };
}

namespace boost {
    void __cdecl call_once(void (__cdecl *func)(), long& flag);
}

// INFERRED: descriptor layout (name at +4, category descriptor at +0xc whose name is at +4)
struct Descriptor {
    void* vtbl;
    RBX::Name* name;
    int pad8;
    Descriptor* category;
};

// INFERRED: container layout: descriptors vector at +0, derived containers vector at +0x18
struct DescriptorContainer {
    std::vector<Descriptor*> descriptors;            // +0x00
    std::vector<DescriptorContainer*> derived;       // +0x18
};

struct ContainerMutex;

// INFERRED: mutex getter (ICF-folded with G3D::Shape::axes)
extern "C" ContainerMutex* __fastcall fn_0056be10(DescriptorContainer* self, int unusedEdx);
// INFERRED: lock/unlock (ICF-folded with GuidRegistryMutex::lock/unlock)
extern "C" void __fastcall fn_00563090(ContainerMutex* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(ContainerMutex* self, int unusedEdx);
// INFERRED: descriptor comparison predicate passed to lower_bound
extern "C" bool __cdecl fn_0056b500(const Descriptor* a, const Descriptor* b);
// INFERRED: once-init function for the static mutex
extern "C" void __cdecl fn_004a7d00();
extern "C" long g_00971004;

extern "C" int __fastcall fn_0056c170(DescriptorContainer* self, int unusedEdx, Descriptor* d);

namespace {

struct ScopedLock {
    ContainerMutex* m;
    explicit ScopedLock(ContainerMutex* mm) : m(mm) { fn_00563090(m, 0); }
    ~ScopedLock() { fn_005630e0(m, 0); }
};

// INFERRED: global list of all descriptors (function static guarded by call_once)
static std::vector<Descriptor*>& allDescriptors()
{
    boost::call_once(&fn_004a7d00, g_00971004);
    static std::vector<Descriptor*> all;
    return all;
}

}

extern "C" int __fastcall fn_0056c170(DescriptorContainer* self, int unusedEdx, Descriptor* d)
{
    ScopedLock lock(fn_0056be10(self, 0));

    std::vector<Descriptor*>::iterator it =
        std::lower_bound(self->descriptors.begin(), self->descriptors.end(), d, fn_0056b500);
    if (it == self->descriptors.end() || *it != d)
        self->descriptors.insert(it, d);

    for (std::vector<DescriptorContainer*>::iterator c = self->derived.begin();
         c != self->derived.end(); ++c)
        fn_0056c170(*c, 0, d);

    std::vector<Descriptor*>::iterator iter = allDescriptors().begin();
    for (; iter != allDescriptors().end(); ++iter)
    {
        Descriptor* other = *iter;
        if (other == d)
            return 0;
        int cmp = RBX::Name::compare(*d->name, *other->name);
        if (cmp < 0)
            break;
        if (cmp == 0)
        {
            if (RBX::Name::compare(*d->category->name, *other->category->name) < 0)
                break;
        }
    }
    allDescriptors().insert(iter, d);
    return 0;
}
