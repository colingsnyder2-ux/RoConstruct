// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp> // 00557330 boost::call_once (Boostonce.cpp exact)
#include "reflection/type.h"
#include "reflection/reflection.h"
#include <boost/any.hpp>
#include "util/SurfaceType.h"
#include <typeinfo>
#include <string>
#include <G3D/CoordinateFrame.h>
#include <G3D/VAR.h>
#include <windows.h>
extern "C" char g_0083fd8c[];
extern "C" char g_00840034[];
extern "C" char g_0097b11c[];
// INFERRED: layout and helper roles taken from the byte-exact analog; types are guesses.

extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();

struct Local_005ee120;
extern "C" Local_005ee120* __fastcall fn_0056c650(Local_005ee120* self, int unusedEdx, void* classDesc, void* type,
    unsigned int a, unsigned int b, unsigned int flags);

extern "C" void fn_005ed620();

struct Local_Binding_005ee120
{
	unsigned int vtable;
	unsigned int getter;
	unsigned int setter;
};

struct Local_005ee120
{
	unsigned int vtable;
	unsigned int data[5];
	void* descriptor;
	Local_Binding_005ee120* binding;
};

extern "C" Local_005ee120* __fastcall fn_005ee120(Local_005ee120* self, int unusedEdx, unsigned int a, unsigned int b,
    unsigned int getter, unsigned int setter, unsigned int flags)
{
	boost::call_once(fn_005ed620, *reinterpret_cast<long*>(g_0097b11c));
	void* type = fn_005ed5c0();
	void* cls = fn_0059c7f0();
	fn_0056c650(self, 0, cls, type, a, b, flags);
	self->descriptor = type;
	self->vtable = (unsigned)g_00840034;
	Local_Binding_005ee120* bind = reinterpret_cast<Local_Binding_005ee120*>((int)::operator new(12));
	if (bind)
	{
		bind->vtable = (unsigned)g_0083fd8c;
		bind->getter = getter;
		bind->setter = setter;
	}
	self->binding = bind;
	return self;
}

// 005ef120 = Reflection::Value::operator=<RBX::SurfaceType>: Type::singleton<T>() (call_once 005ed620 / flag
// 0097b11c) followed by boost::any::operator=<T> storing holder<SurfaceType>'s vftable.

template boost::any& boost::any::operator= <RBX::SurfaceType>(const RBX::SurfaceType&);
template RBX::Reflection::Value& RBX::Reflection::Value::operator= <RBX::SurfaceType>(const RBX::SurfaceType&);

void roc_dead_trap()
{
	__debugbreak();
}

// INFERRED: boost::function-style functor manager; 8-byte small buffer, typeid at 0x941238 is the stored functor type.
struct FunctorBuf
{
	const void* a;
	const void* b;
};

struct StoredFunctor
{
	const void* a;
	const void* b;
};

extern "C" void fn_004db700(const FunctorBuf* in, FunctorBuf* out, int op)
{
	if (op == 3)
	{
		out->a = &typeid(StoredFunctor);
		return;
	}
	if (op == 0)
	{
		if (out)
		{
			out->a = in->a;
			out->b = in->b;
		}
		return;
	}
	if (op == 1)
		return;
	const std::type_info* t = (const std::type_info*)out->a;
	out->a = (*t == typeid(StoredFunctor)) ? (const void*)in : 0;
}

extern "C" { char raw_g_0097dad4[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097dad4@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097dad4")
extern "C" { char raw_g_0097da68[sizeof(std::string)]; }
extern "C" { char raw_g_0097daa0[sizeof(std::string)]; }
extern "C" { char raw_g_0097f3b4[sizeof(std::string)]; }
extern "C" { char raw_g_0097386c[sizeof(G3D::CoordinateFrame)]; }
extern "C" { char raw_g_973908[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973908@@3VVAR@G3D@@A=_raw_g_973908")
extern "C" { char raw_g_973960[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973960@@3VVAR@G3D@@A=_raw_g_973960")
extern "C" { char raw_g_973940[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973940@@3VVAR@G3D@@A=_raw_g_973940")
extern "C" { char raw_g_9738d0[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_9738d0@@3VVAR@G3D@@A=_raw_g_9738d0")

extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
	int field10 = *(int*)((char*)self + 0x10);
	fn_005444a0((void*)arg1, 0, field10, (int)self);
	return arg1;
}

// INFERRED: identity function, returns first stack arg

// INFERRED: returns arg + 4 (pointer to a sub-object at offset 4); target is unnamed so fixed fn_ name is used.

// INFERRED: unnamed class; callee takes 3 stack args per the convention note,
// but the target pushes only one (field at +0x18), so the others are unused here.
struct Fn54cec0Obj
{
	char pad[0x18];
	int field18;
};

extern "C" char* fn_00541da0(char* self);

extern "C" int __fastcall fn_0054cec0(Fn54cec0Obj* self, int unusedEdx)
{
	// INFERRED: the callee is a plain cdecl-style call with one pushed arg and
	// caller-cleanup (add esp, 4), so it is declared separately here.
	return ((int(__cdecl*)(int))fn_00541da0)(self->field18);
}

struct Mat4
{
	float m[16];
};

struct Q2Global9336b0
{
	void forward(int);
};

// real name: RBX CXTPReportDataAllocatorData::ms_dwRefs (0x97e10c, .bss) - alias needed if renamed
volatile long g_0097e10c = 0;
// 0x97273c .bss
extern "C" long g_registryOnceFlag = 0;
// 0x96df6c .bss (real name: ATL throttleCriticalSection local static, a CCriticalSection)
CRITICAL_SECTION g_viewCs;
Q2Global9336b0 g_q2_9336b0;
// 0x942850 .data identity matrix
Mat4 g_identity = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
// .rdata 0x81cd1c ColourValue::White
extern const float g_white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// .rdata 0x84d750 particle script text
extern const char g_0084d750[] =
    "sparkle/sparkle1\n{\n\tquota\t40\n\tmaterial\tsparkle/sparkleMatl\n\tparticle_width\t1\n\tparticle_height\t1\n\tcull_each\tfalse\n\trenderer\tbillboard\n\tsorted\tfalse\n\tlocal_space\tfalse\n\titeration_interval\t0\n\tnonvisible_update_timeout\t0\n\tbillboard_type\tpoint\n\tbillboard_origin\tcenter\n\tbillboard_rotation_type\tvertex\n\tcommon_up_vector\t0 1 0\n\tpoint_rendering\tfalse\n\taccurate_facing\tfalse\n\n\temitter Point\n\t{\n\t\tangle\t180\n\t\tcolour\t0.3 0.3 0.3 .6\n\t\tcolour_range_start\t0.25 0.25 0.25 1\n\t\tcolour_range_end\t0.5 0.5 0.5 1\n\t\tdirection\t0 -1 0\n\t\temission_rate\t160\n\t\tposition\t0 0 0\n\t\tvelocity_min\t5\n\t\tvelocity_max\t10\n\t\tduration\t.2\n\t\ttime_to_live\t1\n\t}\n\n\taffector Rotator\n\t{\n\t\trotation_speed_range_end 360\n\t\trotation_range_start 0\n\t\trotation_range_end   360\n\t}\n\n}\n";
