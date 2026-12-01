// INFERRED: class unknown; plain getter of dword at +0x70.
struct Fn004781c0Obj {
    char pad[0x70];
    int field70;
};

extern "C" int __fastcall fn_004781c0(Fn004781c0Obj* self, int unusedEdx)
{
    return self->field70;
}

#include <string>
#include <stdlib.h>

// INFERRED: this is G3D RenderDevice::setDrawBuffer(Buffer b); RenderDevice layout is not
// available, so members are accessed by raw offset.
class RenderDevice;

namespace G3D {
namespace _internal {
void _releaseInputGrab_();
void _restoreInputGrab_();
}
}

extern "C" void __stdcall glDrawBuffer(unsigned int mode);

// INFERRED: G3D assertion hook (function pointer at 0x94278c), 6 cdecl args
extern "C" bool (*G3D_assertionHook)(const char* expr, const std::string& msg,
                                     const char* file, int line,
                                     bool& ignoreAlways, bool useGuiPrompt);

// INFERRED: per-assertion "ignore always" flags (0x96f055 / 0x96f054)
static bool s_ignoreNoFb = false;
static bool s_ignoreFb = false;

static inline int& intAt(RenderDevice* self, int off)
{
    return *(int*)((char*)self + off);
}

extern "C" void __fastcall fn_00478690(RenderDevice* self, int unusedEdx, int b)
{
    intAt(self, 0x78)++;

    if (b == 10)
        return;

    if (intAt(self, 0x3e8) == 0) {
        if (!s_ignoreNoFb && (b < 0 || b > 10)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Drawing to a color buffer is only supported by application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_NONE) && (b <= BUFFER_CURRENT)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a1,
                                           s_ignoreNoFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    } else {
        if (!s_ignoreFb && (b < 10 || b > 0x1a)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Visible buffers cannot be specified for application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_CURRENT) && (b <= BUFFER_COLOR15)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a4,
                                           s_ignoreFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    }

    if (b != intAt(self, 0x3e4)) {
        intAt(self, 0x70)++;
        intAt(self, 0x3e4) = b;
        glDrawBuffer((unsigned int)intAt(self, 0x80 + b * 4));
    }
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

#pragma optimize("g", off)

// INFERRED: Member declaration aliases the native VAR constructor.
namespace G3D {
struct VARCtor {
    void construct();
};
}

#pragma comment(linker, "/alternatename:?construct@VARCtor@G3D@@QAEXXZ=??0VAR@G3D@@QAE@XZ")

extern "C" G3D::VARCtor g_009738d0;
extern "C" void __cdecl fn_007fc680();
extern "C" int __cdecl atexit(void (__cdecl*)());

extern "C" void __cdecl fn_007f2720()
{
    g_009738d0.construct();
    atexit(fn_007fc680);
}

#pragma optimize("g", off)

namespace G3D {
struct VAR { VAR(); char pad[1]; };
}

// INFERRED: global static VAR object constructed at startup, destructor registered via atexit
G3D::VAR g_00973940;
extern "C" void fn_007fc690(void);
extern "C" int __cdecl atexit(void (__cdecl *f)(void));

extern "C" void fn_007f2740(void)
{
    g_00973940.VAR::VAR();
    atexit(fn_007fc690);
}
