// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp> // 00557330 boost::call_once (Boostonce.cpp exact)
#include "reflection/type.h"
#include "util/SurfaceType.h"
#include <G3D/CoordinateFrame.h>
#include <G3D/VAR.h>
// 005ef120 = Reflection::Value::operator=<RBX::SurfaceType>: Type::singleton<T>() (call_once 005ed620 / flag
// 0097b11c) followed by boost::any::operator=<T> storing holder<SurfaceType>'s vftable.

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
