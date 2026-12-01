// INFERRED: minimal local declarations; the real headers are not shown.
namespace RBX {
class RunService;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}
}

// INFERRED: the global's real type is SignalDesc<RunService, void(float)>, as the mangled ctor name shows.
typedef RBX::Reflection::SignalDesc<RBX::RunService, void (__cdecl*)(float)> PlayerRemovingDesc;

PlayerRemovingDesc event_PlayerRemoving("PlayerRemoving", "player");

extern "C" char g_00823244[];   // INFERRED: unnamed global at 0x00823244 in the original
extern "C" char g_00823258[];   // INFERRED: unnamed global at 0x00823258 in the original
extern "C" char g_00823260[];   // INFERRED: unnamed global at 0x00823260 in the original
extern "C" int __fastcall fn_004a0020(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __cdecl atexit(void (__cdecl *)(void));
extern "C" void fn_007fbb70(void);

// INFERRED: global object at 0x970c48 is a static signal/event object constructed with 3 args
extern char g_00970c48[];

extern "C" void fn_007f1bd0(void)
{
    // INFERRED: original thiscall leaves edx unset; uninitialized dummy avoids the xor
    int unusedEdx;
    fn_004a0020(g_00970c48, unusedEdx, ((int)&g_00823244), ((int)&g_00823258), ((int)&g_00823260));
    atexit(fn_007fbb70);
}

#include <intrin.h>

namespace RBX { namespace Render {

__int64 __cdecl GetCyclesDifference(void (__cdecl *func)(unsigned int), unsigned int arg)
{
    unsigned int startLo, startHi, endLo, endHi;
    __try
    {
        // INFERRED: timestamps kept in try-local 64-bit temporaries and split
        // into 32-bit halves only after the second rdtsc.
        unsigned __int64 s = __rdtsc();
        func(arg);
        unsigned __int64 e = __rdtsc();
        endHi = (unsigned int)(e >> 32);
        endLo = (unsigned int)e;
        startHi = (unsigned int)(s >> 32);
        startLo = (unsigned int)s;
    }
    __except (1)
    {
        // INFERRED: fault in func yields 0.
        return 0;
    }
    // INFERRED: the end-high term is a real multiply (__allmul); the start-high term is a shift.
    return (__int64)endHi * 4294967296LL
         - ((__int64)startHi << 32)
         - (__int64)startLo
         + (__int64)endLo;
}

} }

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
