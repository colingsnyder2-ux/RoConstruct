#include <string>
#include <G3D/RegistryUtil.h>

namespace RBX { namespace Render {

static __declspec(noinline) std::string getCPUMake()
{
	std::string cpuName;
	if (G3D::RegistryUtil::readString(
		"HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
		cpuName))
	{
		return cpuName;
	}
	else
	{
		// INFERRED: fallback literal at 0x819e10 is not shown in the disassembly; "Unknown" is a guess.
		return "Unknown";
	}
}

} }

// INFERRED: thin caller so MSVC compiles static getCPUMake with internal-linkage IPA matching RenderSpecData.cpp.
std::string Local_00501590_keep()
{
	return RBX::Render::getCPUMake();
}

extern "C" void fn_005014b0(unsigned int n);
extern "C" void fn_00501520(unsigned int n);

namespace RBX { namespace Render {

// 0x00501400
__int64 GetCyclesDifference(void (*fn)(unsigned int), unsigned int n);

int getCPUSpeed()
{
    int speed;
    bool ok;
    {
        std::string key("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz");
        ok = G3D::RegistryUtil::readInt32(key, speed);
    }

    if (ok && speed > 300)
        return speed;

    // INFERRED: fallback measurement of cycle count difference between two delay loops
    __int64 a = 0;
    __int64 b = 0;
    for (int i = 0; i < 2; ++i)
    {
        a += GetCyclesDifference(fn_005014b0, 50);
        b += GetCyclesDifference(fn_00501520, 50);
    }

    // INFERRED: result kept as a 64-bit value (explains the dead high-word store in the original)
    __int64 mhz = (a - b) / 2;
    mhz = mhz / 50;
    mhz = mhz / 1000;

    if (mhz < 100 || mhz > 50000)
    {
        // INFERRED: default of 1400 MHz when the measurement is out of range
        mhz = 1400;
    }
    return (int)mhz;
}

} }

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946364[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_0059a910(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00946364)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: layout from the disassembly only; field names are guesses.
struct Vec4f { float x, y, z, w; };

struct Func685e30Obj {
    int   f0;
    char  b4;
    int   f8;
    int   fC;
    Vec4f v;
    float p0, p1, p2;
};

// INFERRED: float constant at 0x0081c3b8, name is a guess.
extern "C" float g_float_0081c3b8;

extern "C" void __fastcall fn_00685e30(Func685e30Obj* self, int unusedEdx)
{
    self->v.x = 1.0f; self->v.y = 1.0f; self->v.z = 1.0f; self->v.w = 1.0f;
    self->f0 = 0;
    self->b4 = 0;
    self->f8 = 0;
    Vec4f t = { g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8 };
    self->v = t;
    self->fC = 2;
    self->p0 = 0.0f;
    self->p1 = 0.0f;
    self->p2 = 0.0f;
}

// INFERRED: the disassembly is truncated after 0x6868c2, so this is a partial draft.
// It covers the setup, the sin/cos tables and the first ring loop only.
#include <math.h>

extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

// INFERRED: the render context is a vtable-only object; slots come from the disassembly offsets.
struct RenderCtx {
    virtual void pad() {}
};

struct ShapeDesc {
    int   kind;        // 0x00
    char  flag;        // 0x04
    int   mirror;      // 0x08
    int   capKind;     // 0x0c
    float lineWidth;   // 0x10
    int   pad14[3];
    float ox, oy, oz;  // 0x20..0x28
};

static const float kTwoPi = 6.2831853f; // INFERRED: stands in for the Ogre Math::PI global used by the original

extern "C" void __stdcall fn_00685ea0_impl(ShapeDesc* d, RenderCtx* ctx, void* provider,
                                           float a, float b, float c,
                                           int segs, int rings, int extra)
{
    float sinT[240], cosT[240];
    if (segs >= 240) segs = 239;
    else if (segs < 2) return;
    if (rings < 1) return;
    if (a == 0.0f || b == 0.0f || c == 0.0f) return;

    float dx = a - b;
    float len = sqrtf(dx * dx + c * c);
    if (len == 0.0f) return;

    for (int i = 0; i < segs; ++i) {
        float ang = (float)i * kTwoPi * (float)rings / (float)segs;
        sinT[i + 1] = sinf(ang);
        cosT[i + 1] = cosf(ang);
    }
    sinT[segs] = sinT[0];
    cosT[segs] = cosT[0];
    // INFERRED: the remainder (ring/cap emission via vtable +0xe0/+0xf0/+0xfc/+0x10c/+0x118/+0x11c) is not visible.
    (void)d; (void)ctx; (void)provider; (void)extra;
}

// INFERRED: disassembly is truncated at 0x6882fe. This draft covers the prologue, the sin/cos tables and the first (mode 0) arc outline only.

struct Canvas {
    virtual void v00() {}
};

struct ArcStyle {
    unsigned int segments;   // +0
    bool outline;            // +4
    int flip;                // +8
    int mode;                // +0xc
    float lineWidth;         // +0x10
    float pad[3];
    float color[3];          // +0x20..+0x28
};

extern "C" Canvas* __fastcall fn_00687860_getCanvas(void* self, int unusedEdx, void* a);
extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

extern "C" void __fastcall fn_00687860(ArcStyle* self, int unusedEdx, void* host, Canvas* canvas,
                                       int a3, float startAngle, float sweep, int steps,
                                       int rings, float a8, float radiusScale)
{
    float sinT[0x1e1];
    float cosT[0x1e1];

    if (!canvas)
        canvas = fn_00687860_getCanvas(host, 0, canvas);

    if (steps >= 0xf0)
        steps = 0xef;
    else if (steps < 2)
        return;
    if (rings < 1)
        return;
    if (sweep == 0.0f || startAngle == 0.0f)
        return;

    const float step = (sweep * 3.14159265f * a8) / (float)steps;
    for (int i = 0; i <= steps; ++i) {
        float a = startAngle + step * (float)i;
        sinT[i] = (float)sin((double)a);
        cosT[i] = (float)cos((double)a);
    }
    (void)sinT; (void)cosT; (void)self; (void)radiusScale; (void)a3;
}

// INFERRED: partial draft. The disassembly was truncated at 0x689e8x, so only the
// prologue, the sin/cos table setup and the first switch case are recovered.

struct Painter {
    virtual void v00(); // INFERRED: slots up to 0xdc unnamed
    int pad[0];
};

struct ShapeParams {
    int mode;     // 0x00
    char flag4;   // 0x04
    int flag8;    // 0x08
    int kind;     // 0x0c
    float f10;    // 0x10
    float pad14[3];
    float ox, oy, oz; // 0x20,0x24,0x28
};

extern "C" int fn_006a0920(int a1);

extern "C" void fn_006892d0(ShapeParams* self, int unusedEdx, void* ctx, void* dev,
                            float scale, int cols, int rows, int a5, int a6, int a7, int a8)
{
    // INFERRED: names guessed. Full body is not recoverable from the truncated listing.
    static const float PI_ = 3.14159265f; // INFERRED: really Ogre::Math::PI via import
    float sinX[0xf0], cosX[0xf0], sinY[0xf0], cosY[0xf0];
    float sinX2[0xf0], cosX2[0xf0];
    float sinY2[0xf0], cosY2[0xf0];
    if (cols >= 0xf0) cols = 0xef;
    if (rows >= 0xf0) rows = 0xef;
    if (cols < 2 || rows < 1 || scale == 0.0f)
        return;
    bool wide = (self->mode == 0);
    bool b2f = false;
    if (self->mode == 1) {
        b2f = (self->kind != 0);
        if (self->kind == 1)
            wide = true;
    }
    for (int i = 0; i < cols; ++i) {
        float a = (float)i * PI_ * scale / (float)rows;
        sinX[i] = 0; cosX[i] = 0;
        (void)a;
    }
    (void)sinY; (void)cosY; (void)sinX2; (void)cosX2; (void)sinY2; (void)cosY2;
    (void)wide; (void)b2f; (void)ctx; (void)dev;
    (void)a5; (void)a6; (void)a7; (void)a8;
}
