// INFERRED: no headers were supplied, so the types below are minimal local stand-ins.
// INFERRED: the call shapes (Vector3 by value, ctor tail args, buildFace args) are read off the disassembly.
#include <new>

extern "C" int fn_006a0920(int a1);

struct Vector3 { float x, y, z; };
struct Vector2 { float x, y; };

struct Level {
    virtual ~Level();
    int refCount;
    Level(int primitive);
};

struct LevelPtr {
    Level* p;
};

struct LevelArray {
    void append(LevelPtr* const& v);
};

struct Mesh {
    int vtbl;
    LevelArray levels;
    Mesh();
};

struct LevelBuilder {
    int pad[16];
    float uvScaleX;
    float uvScaleY;
    LevelBuilder(LevelPtr& level, Vector3 size, int arg);
    void buildFace(int normalId, int purpose);
};

Vector3* mapToUvw_Legacy(Vector3* out, const Vector3* size, int normalId);
Vector2 x0y0(const Vector3* v);
extern const float kUvScale;

extern "C" Mesh* __fastcall fn_004fd270(Mesh* self, int unusedEdx, const Vector3* size, int normalId, int arg3)
{
    LevelPtr level;
    Level* raw = (Level*)fn_006a0920(0x28);
    level.p = raw ? new (raw) Level(5) : 0;

    self->levels.append(&level);

    LevelBuilder builder(level, *size, 0);
    Vector3 tmp;
    Vector2 uv = x0y0(mapToUvw_Legacy(&tmp, size, normalId));
    builder.uvScaleX = uv.x * kUvScale / size->x;
    builder.uvScaleY = uv.y * kUvScale / size->y;
    builder.buildFace(normalId, 1);
    return self;
}

// INFERRED: no native headers available for these classes; the types below are local stand-ins and the callees use the fn_ convention.
struct V3 { float x, y, z; };
struct V2 { float x, y; };

struct RC {
    void** vtbl;
    long refs;
};

extern "C" {
    __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
    __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
    extern char vtbl_00827184[];
    void __fastcall fn_00548570(void* self, int unusedEdx);
    int fn_006a0920(int a1);
    void __fastcall fn_004dd2e0(void* self, int unusedEdx, int prim);
    void __fastcall fn_004dcbb0(void* arr, int unusedEdx, RC** p);
    void __fastcall fn_004fd430(void* self, int unusedEdx, RC** level, V3 size, int a, int b);
    V3* fn_005ec9d0(V3* out, const V3* in, int face, RC** level);
    const V2* __fastcall fn_005185d0(const V3* self, int unusedEdx);
    void __fastcall fn_00500ca0(void* builder, int unusedEdx, int face, int purpose);
    void __fastcall fn_0045ad90(RC* self, int unusedEdx);
}
extern "C" const float g_const_0081c434;

static void release(RC* p)
{
    if (p && InterlockedDecrement(&p->refs) == 0) {
        fn_0045ad90(p, 0);
        if (p)
            ((void* (__thiscall*)(RC*, int))p->vtbl[0])(p, 1);
    }
}

extern "C" void* __fastcall fn_004fd960(char* self, int unusedEdx, const V3* size, int face, const V2* scale)
{
    fn_00548570(self, 0);
    *(void**)self = vtbl_00827184;
    *(int*)(self + 0x84) = 3;

    RC* level = (RC*)fn_006a0920(0x28);
    if (level)
        fn_004dd2e0(level, 0, 5);

    RC* ref = 0;
    if (level) {
        ref = level;
        InterlockedIncrement(&level->refs);
    }
    fn_004dcbb0(self + 0xc, 0, &ref);

    char builder[0x10];
    V3 sz = *size;
    fn_004fd430(builder, 0, (RC**)&level, sz, 0, 0xc);

    V3 uvw;
    fn_005ec9d0(&uvw, size, face, (RC**)&level);
    const V2* o = fn_005185d0(&uvw, 0);
    float c = g_const_0081c434;
    float u = (o->x * c) / scale->x;
    float v = (c * o->y) / scale->y;
    *(float*)(builder + 0x18) = u; // INFERRED: builder uv scale slots
    *(float*)(builder + 0x1c) = v;
    fn_00500ca0(builder, 0, face, 1);

    release(*(RC**)(builder + 0xc)); // INFERRED: builder-held level ref
    release(ref);
    return self;
}

// INFERRED: class layout unknown; only touched fields declared via offsets.
struct GLState {
    char pad0[0x70];
    int counterA;          // 0x70
    char pad1[0x04];
    int counterB;          // 0x78
    char pad2[0x45c - 0x7c];
    float color[3];        // 0x45c..0x464
};

// INFERRED: global GL material cache (ambient-ish vec4) at 0x96f024
extern float g_materialCache[4];

extern "C" void __stdcall glMaterialfv(unsigned int face, unsigned int pname, const float* params);

extern "C" void __fastcall fn_00476a70(GLState* self, int unusedEdx, const float* v)
{
    self->counterB++;
    if (v[0] != self->color[0] || v[1] != self->color[1] || v[2] != self->color[2]) {
        self->color[0] = v[0];
        self->color[1] = v[1];
        self->color[2] = v[2];
        g_materialCache[0] = v[0];
        g_materialCache[1] = v[1];
        g_materialCache[2] = v[2];
        g_materialCache[3] = 1.0f;
        glMaterialfv(0x408, 0x1202, g_materialCache);
        self->counterA++;
    }
}
