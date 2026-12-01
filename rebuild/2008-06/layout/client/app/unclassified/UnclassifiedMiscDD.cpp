// INFERRED: static cache lookup (map find-or-insert keyed by Vector3+NormalId) creating TorsoMesh
namespace boost { void __cdecl call_once(void (__cdecl *)(), long&); }
namespace RBX {
struct GuidRegistryMutex { void lock(); void unlock(); };
namespace ViewNew { struct TorsoMesh; }
}
namespace G3D { struct Vector3 { float x, y, z; }; }

extern "C" void __cdecl fn_004d9870();
extern "C" long g_00972748;
extern "C" char* g_00972730;
extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
extern "C" void* __cdecl operator_new_006a0920(unsigned);
extern "C" RBX::ViewNew::TorsoMesh* __fastcall fn_004fa700(void* self, int unusedEdx, const G3D::Vector3* v, int normalId);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);

struct MapNode { MapNode* left; MapNode* parent; MapNode* right; float key[4]; void* pad; void* value; };

extern "C" void* __cdecl fn_004ee750(const G3D::Vector3* v, int normalId)
{
    boost::call_once(fn_004d9870, g_00972748);
    char* reg = g_00972730;
    RBX::GuidRegistryMutex* mtx = (RBX::GuidRegistryMutex*)(reg + 0x10);
    mtx->lock();
    G3D::Vector3 key = *v;
    char* map = reg + 0x1c;
    int it = 0;
    int dummyKey[1];
    (void)dummyKey;
    fn_004e8690(map, 0, (int)&it, (int)&key);
    void* result;
    MapNode* head = *(MapNode**)map;
    MapNode* found = (MapNode*)it;
    if (found == *(MapNode**)(map + 0x18)) {
        void* mem = (void*)(unsigned)fn_006a0920(0, 0, 0x8c);
        RBX::ViewNew::TorsoMesh* mesh = 0;
        if (mem)
            mesh = fn_004fa700(mem, 0, v, normalId);
        int slot = fn_004ea140(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, mesh);
        result = mesh;
    } else {
        result = ((MapNode*)found)->value;
    }
    (void)head;
    mtx->unlock();
    return result;
}

// INFERRED: all callees are raw externs; the registry layout is read from the disassembly only.
struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

struct TorsoKey { Vec3 v; int normalId; Vec2 uv; };

struct Registry {
    char pad[0x10];
    char mutex[0x2c];   // lock object at +0x10
    char map[1];        // map at +0x3c
};

extern "C" void __cdecl fn_00557330(void (*init)(), long* flag);
extern "C" void __cdecl fn_004d9870();
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e8720(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ea000(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_004fa880(void* self, int unusedEdx, const Vec3* a, int n, const Vec2* b);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);

extern Registry* g_torsoRegistry;   // 0x972730
extern long g_torsoRegistryOnce;    // 0x972748

struct Lock {
    void* m;
    explicit Lock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~Lock() { fn_005630e0(m, 0); }
};

extern "C" void* fn_004ee8b0(const Vec3* pos, int normalId, const Vec2* uv)
{
    fn_00557330(fn_004d9870, &g_torsoRegistryOnce);
    Registry* r = g_torsoRegistry;
    Lock lock(r->mutex);

    TorsoKey key;
    key.v = *pos;
    key.normalId = normalId;
    key.uv = *uv;

    void* map = r->map;
    int found = 0;
    fn_004e8720(map, 0, (int)&found, (int)&key);
    int end = *(int*)((char*)map + 0x18);

    if (found == end) {
        void* mem = (void*)fn_006a0920(0, 0, 0x8c);
        void* mesh = mem ? fn_004fa880(mem, 0, pos, normalId, uv) : 0;
        int slot = fn_004ea000(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, mesh);
        return mesh;
    }
    return *(void**)(found + 0x24);
}
