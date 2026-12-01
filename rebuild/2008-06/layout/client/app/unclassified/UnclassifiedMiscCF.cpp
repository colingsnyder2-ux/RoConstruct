// INFERRED: layout from disassembly only; no native class header exists for this object.
// Sorted-insert of a listener into this->vec at +0x0, then recursive notify of children at +0x18,
// then sorted-insert into a function-local static global vector.
#include <vector>
#include <algorithm>

struct NameRef { int pad[1]; int key; };
struct Entry { int pad0; NameRef* a; int pad1; NameRef* b; };

extern "C" int __fastcall fn_0056fff0(void* self, int unusedEdx, Entry* a1);
extern "C" int fn_006a0920(int a1);

struct GuidLock { void lock(); void unlock(); };
extern "C" GuidLock* __fastcall fn_0056fe30(void* self);

extern "C" int fn_0041faa0(NameRef* a, NameRef* b); // Name::compare

// comparator passed to lower_bound at 0x56b500
extern "C" bool fn_0056b500(const Entry* a, const Entry* b);

struct ListenerHolder {
    std::vector<Entry*> sorted;      // INFERRED: +0x00 (debug-iterator layout)
    char pad[0x0c];
    std::vector<ListenerHolder*> children; // INFERRED: +0x18
};

static std::vector<Entry*> g_registry; // INFERRED: 0x974cb8 function-local static

extern "C" int __fastcall fn_0056fff0(void* self, int unusedEdx, Entry* a1)
{
    ListenerHolder* h = (ListenerHolder*)self;
    GuidLock* lk = fn_0056fe30(self);
    lk->lock();

    std::vector<Entry*>::iterator it =
        std::lower_bound(h->sorted.begin(), h->sorted.end(), a1, fn_0056b500);
    if (it == h->sorted.end() || *it != a1)
        h->sorted.insert(it, a1);

    for (std::vector<ListenerHolder*>::iterator c = h->children.begin();
         c != h->children.end(); ++c)
        fn_0056fff0(*c, 0, a1);

    std::vector<Entry*>::iterator g = g_registry.begin();
    for (; g != g_registry.end(); ++g) {
        Entry* e = *g;
        if (e == a1)
            goto done;
        int r = fn_0041faa0(e->a, a1->a);
        if (r < 0) break;
        if (r == 0 && fn_0041faa0(e->b, a1->b) < 0) break;
    }
    g_registry.insert(g, a1);
done:
    lk->unlock();
    return 0;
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

// INFERRED: class unknown; plain getter of dword at +0x70.
struct Fn004781c0Obj {
    char pad[0x70];
    int field70;
};

extern "C" int __fastcall fn_004781c0(Fn004781c0Obj* self, int unusedEdx)
{
    return self->field70;
}

// INFERRED: this is G3D::RenderDevice::setLight(int i, const GLight* light).
// The RenderDevice header is not available, so the object is accessed through
// raw byte offsets. Minimal G3D types are declared locally with the layouts
// the disassembly implies.

namespace G3D {

class Color3 { // INFERRED: exe mangles Color3/GLight as class (V): ?AV01@M, QAEAAV01@ABV01@
public:
    float r, g, b;
    Color3 operator*(float s) const;
};

struct CoordinateFrame;

class GLight {
public:
    float  position[4];      // 0x00
    float  spotDirection[3]; // 0x10
    double spotCutoff;       // 0x20
    double attenuation[3];   // 0x28, 0x30, 0x38
    Color3 color;            // 0x40
    bool   enabled;          // 0x4c
    bool   specular;         // 0x4d
    bool   diffuse;          // 0x4e
    // sizeof == 0x50

    bool operator!=(const GLight& other) const;
    GLight& operator=(const GLight& other);
};

int  glGetInteger(unsigned int which);
void glLoadMatrix(const CoordinateFrame& cf);

} // namespace G3D

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glMatrixMode(unsigned int mode);
__declspec(dllimport) void __stdcall glPushMatrix(void);
__declspec(dllimport) void __stdcall glPopMatrix(void);
__declspec(dllimport) void __stdcall glLoadIdentity(void);
__declspec(dllimport) void __stdcall glLightfv(unsigned int light, unsigned int pname, const float* params);
__declspec(dllimport) void __stdcall glLightf(unsigned int light, unsigned int pname, float param);
}

using namespace G3D;

extern "C" void __fastcall fn_00478a00(void* selfv, int unusedEdx, int i, const GLight* light)
{
    char* self = (char*)selfv;

    ++*(int*)(self + 0x78);
    unsigned int gi = 0x4000 + i;

    if (light == 0) {
        if (self[i + 0x3a0]) {
            self[i + 0x3a0] = 0;
            self[0x3bd] = 1;
            glDisable(gi);
        }
        ++*(int*)(self + 0x70);
        return;
    }

    if (!self[i + 0x3a0]) {
        glEnable(gi);
        self[i + 0x3a0] = 1;
        self[0x3bd] = 1;
    }

    GLight* stored = (GLight*)(self + 0x120 + i * 0x50);
    if (*stored != *light) {
        self[0x3bd] = 1;
        *stored = *light;

        ++*(int*)(self + 0x70);

        float black[4];
        black[0] = 0.0f;
        black[1] = 0.0f;
        black[2] = 0.0f;
        black[3] = 1.0f;

        float scale = (float)*(double*)(self + 0x10);
        Color3 c = light->color * scale;
        float col[4];
        col[0] = c.r;
        col[1] = c.g;
        col[2] = c.b;
        col[3] = 1.0f;

        int oldMode = glGetInteger(0xBA0);
        glMatrixMode(0x1700);
        glPushMatrix();
        glLoadIdentity();
        glLoadMatrix(*(const CoordinateFrame*)(self + 0x808));

        glLightfv(gi, 0x1203, light->position);
        glLightfv(gi, 0x1204, light->spotDirection);
        glLightf(gi, 0x1206, (float)light->spotCutoff);
        glLightfv(gi, 0x1200, black);
        glLightfv(gi, 0x1201, light->diffuse ? col : black);
        glLightfv(gi, 0x1202, light->specular ? col : black);
        glLightf(gi, 0x1207, (float)light->attenuation[0]);
        glLightf(gi, 0x1208, (float)light->attenuation[1]);
        glLightf(gi, 0x1209, (float)light->attenuation[2]);

        glPopMatrix();
        glMatrixMode((unsigned int)oldMode);
    }
}

// INFERRED: no headers were available, so the callee declarations below are
// local and written to produce the same mangled names as the originals.
namespace Wml {
    template <class Real>
    class ConvexHull3 {
    public:
        int GetType() const;
    };
}

namespace G3D {
    int iClamp(int val, int low, int hi);
}

// INFERRED: the owning class is unknown; the sub-object at +0xc is used as the hull.
struct FnObj_0054aca0 {
    char pad[0xc];
    Wml::ConvexHull3<float> hull;
};

extern "C" int __fastcall fn_0054aca0(FnObj_0054aca0* self, int unusedEdx, double x)
{
    // clamp((int)(GetType() * x), 0, GetType() - 1)
    int hi = self->hull.GetType() - 1;
    int n = self->hull.GetType();
    int v = (int)((double)n * x);
    return G3D::iClamp(v, 0, hi);
}
