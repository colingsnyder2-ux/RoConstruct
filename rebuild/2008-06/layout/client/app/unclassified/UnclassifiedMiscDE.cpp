// INFERRED: the target is a cached factory. It looks up a 24-byte key
// (Vector3, int, Vector2) in a map guarded by a mutex. On a miss it creates
// a new 0x8c-byte object and stores it in the map. On a hit it returns the
// cached pointer.

extern "C" {
void fn_00557330(void (*once)(), long* flag);                       // boost::call_once
void fn_004d98d0();                                                 // once-init routine
extern long g_once_flag_0097274c;
extern char* g_registry_00972734;                                   // singleton registry

void __fastcall fn_00563090(void* mutex, int unusedEdx);            // GuidRegistryMutex::lock
void __fastcall fn_005630e0(void* mutex, int unusedEdx);            // GuidRegistryMutex::unlock
int  __fastcall fn_004e8720(void* self, int unusedEdx, int a1, int a2);
int  __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
int  __fastcall fn_005004d0(void* self, int unusedEdx, int a1, int a2, int a3);
int  __fastcall fn_004ea000(void* self, int unusedEdx, int a1);
void __fastcall fn_00598fa0(void* self, int unusedEdx, int ptr);    // ReferenceCountedPointer<Texture>::setPointer
}

namespace {
struct LockGuard {
    void* m;
    explicit LockGuard(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~LockGuard() { fn_005630e0(m, 0); }
};

struct Key {
    float x, y, z;
    int   i;
    float u, v;
};
}

extern "C" int fn_004ef7b0(const float* a, int b, const float* c)
{
    fn_00557330(fn_004d98d0, &g_once_flag_0097274c);

    char* reg = g_registry_00972734;
    LockGuard guard(reg + 0x10);

    Key key;
    key.x = a[0];
    key.y = a[1];
    key.z = a[2];
    key.i = b;
    key.u = c[0];
    key.v = c[1];

    char* map = reg + 0x3c;

    // equal_range-style lookup: range[0] = lower bound, range[1] = upper bound
    int range[2];
    fn_004e8720(map, 0, (int)range, (int)&key);

    int endMarker = *(int*)(map + 0x18);

    if (range[1] == endMarker) {
        // not found: create and insert
        int mem = fn_006a0920(0, 0, 0x8c);
        int obj = 0;
        if (mem)
            obj = fn_005004d0((void*)mem, 0, (int)a, b, (int)c);
        int slot = fn_004ea000(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, obj);
        return obj;
    }

    // found: return cached value stored in the node
    return *(int*)((char*)range[1] + 0x24);
}

#include <stdlib.h>
#include <math.h>

// The original object was built with /fp:fast; reproduce that at function scope.
#pragma float_control(precise, off, push)

// INFERRED: local stand-in for G3D::Vector3 (12 bytes, returned via hidden pointer).
struct FnVec3 {
    float x, y, z;
};

// G3D uniformRandom(-1, 1)
static inline float fnUniformRandom(float low, float high)
{
    return (rand() * (high - low) / (float)RAND_MAX) + low;
}

// G3D Vector3::random(): rejection-sample inside the unit sphere, then unitize.
// INFERRED: exported symbol name per the convention; hidden-pointer return written as an explicit pointer.
extern "C" FnVec3* fn_00518650(FnVec3* result)
{
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    do {
        // Arguments are evaluated right to left: the first rand() call feeds z.
        float z = fnUniformRandom(-1.0f, 1.0f);
        float y = fnUniformRandom(-1.0f, 1.0f);
        float x = fnUniformRandom(-1.0f, 1.0f);
        result->x = x;
        result->y = y;
        result->z = z;
    } while (result->x * result->x + result->y * result->y + result->z * result->z >= 1.0f);

    float fMagnitude = (float)sqrt((double)(result->x * result->x + result->y * result->y + result->z * result->z));
    if (fMagnitude > 1e-06f) {
        float fInv = 1.0f / fMagnitude;
        result->x *= fInv;
        result->y *= fInv;
        result->z *= fInv;
    }
    return result;
}

#pragma float_control(pop)

#include <new>

// INFERRED: no class header was available, so the layout below is reconstructed from the disassembly.
// The unknown callees are declared with the fn_<addr> convention.
extern "C" int __fastcall fn_004d6f60(void* self, int unusedEdx, int arg); // chain_client<...> ctor
extern "C" int __fastcall fn_00540800(void* self, int unusedEdx);          // std::set<int> ctor
extern "C" int __fastcall fn_00540a80(void* self, int unusedEdx);

// INFERRED: the destructors are only declared. They are needed so the compiler emits the
// SEH unwind states 0, 1 and 2 seen in the disassembly.
struct ChainClientBase {
    ChainClientBase(int arg) { fn_004d6f60(this, 0, arg); }
    virtual ~ChainClientBase();
    int field4; // INFERRED: second dword of the base
};

struct IntSetMember {  // INFERRED: 0x20 bytes at +8
    char data[0x20];
    IntSetMember() { fn_00540800(this, 0); }
    ~IntSetMember();
};

struct SubMember {     // INFERRED: 0x20 bytes each at +0x28 and +0x48
    char data[0x20];
    SubMember() { fn_00540a80(this, 0); }
    ~SubMember();
};

struct DerivedClient : public ChainClientBase {
    IntSetMember set;
    SubMember a;
    SubMember b;
    DerivedClient(int arg) : ChainClientBase(arg) {}
    virtual ~DerivedClient();
};

extern "C" DerivedClient* __fastcall fn_0053f0d0(DerivedClient* self, int unusedEdx, int arg)
{
    return new (self) DerivedClient(arg);
}

// INFERRED: arg1 is a render-device-like object with vtable slots 0x38 (set frame) and 0x40 (draw).
// INFERRED: callees are named only by mangled symbol, so they use the fn_ convention.
struct Dev;
struct Dev {
    void** vtbl;
};

struct Pts {
    float* data; // INFERRED: array of 16-byte elements (x,y,z,w)
    int size;
};

extern "C" void* __fastcall fn_004782d0(void* self, int unusedEdx); // CoordinateFrame::CoordinateFrame()
extern "C" const void* fn_007baf10();                                // Color4::zero()

extern const float kA;   // 0x8249f8
extern const float kC;   // 0x819bac
extern const float kB;   // 0x8222f0

typedef void (__fastcall *SetFrameFn)(Dev*, int, void*);
typedef void (__fastcall *DrawFn)(Dev*, int, void*, void*, const void*);

extern "C" void __fastcall fn_00608890(Pts* self, int unusedEdx, Dev* dev)
{
    // INFERRED: one scratch block (CoordinateFrame, then per-item struct reuses it)
    float buf[16];
    void* cf = fn_004782d0(&buf[4], 0);
    ((SetFrameFn)dev->vtbl[0x38 / 4])(dev, 0, cf);

    for (int i = 0; i < self->size; ++i) {
        const float* p = self->data + i * 4;
        float x = p[0], y = p[1], z = p[2], w = p[3];
        buf[0] = 1.0f;
        buf[1] = kA;
        buf[2] = kA;
        buf[3] = kC;
        buf[4] = x;
        buf[5] = 0.0f;
        buf[6] = y;
        buf[7] = z;
        buf[8] = kB;
        buf[9] = w;
        ((DrawFn)dev->vtbl[0x40 / 4])(dev, 0, &buf[4], &buf[0], fn_007baf10());
    }
}

#include <limits>

// INFERRED: this is the static initializer for a G3D Vector3 constant
// (Vector3::inf) built from three inlined calls to G3D::inf().
// inf() holds a function-local static, which explains the repeated guard
// checks on the one guard bit at 0x96f020.
// INFERRED: the three destination floats are the x/y/z members of a global
// Vector3 at 0x973834.
extern float g_00973834;
extern float g_00973838;
extern float g_0097383c;

static inline double g3d_inf()
{
    static double i = std::numeric_limits<double>::infinity();
    return i;
}

extern "C" void fn_007f25e0()
{
    float x = (float)g3d_inf();
    float y = (float)g3d_inf();
    float z = (float)g3d_inf();
    g_00973834 = x;
    g_00973838 = y;
    g_0097383c = z;
}

extern "C" char g_00826be0[];   // INFERRED: unnamed global at 0x00826be0 in the original
struct Local_004d8700 {
    int f(int a, int b, int c);
};

// INFERRED: convertToValue(const std::string&, CoordinateFrame&) takes a single stack arg here (pointer to the 2-dword local)
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8700* __fastcall fn_004d8700(Local_004d8700* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be0);
        return self;
    }
    *(int*)self = 0;
    return self;
}

extern "C" char g_00826be8[];   // INFERRED: unnamed global at 0x00826be8 in the original
// INFERRED: the callee takes (const std::string&, CoordinateFrame&) style args; modeled as the analog's
// pointer-to-local with the two string-ish dwords stored in the local, matching the verified analog.
struct Local_004d8760 {
    int f(int a, int b, int c);
};

extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8760* __fastcall fn_004d8760(Local_004d8760* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be8);
        return self;
    }
    *(int*)self = 0;
    return self;
}
