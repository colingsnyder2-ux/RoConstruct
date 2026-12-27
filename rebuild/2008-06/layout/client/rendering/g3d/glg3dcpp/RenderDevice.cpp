// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the disassembly reads [ebp+8] and [ebp+0xc], so this is a cdecl
// function taking two stack arguments (an object and a RenderDevice*),
// even though the task header says 0 stack dwords.
// INFERRED: all types below are file-local stand-ins, since no headers were shown.
struct RenderDeviceOpaque;
struct IndexHolder;

// INFERRED: global byte flag at 0x009738a1 (a skip/disable flag)
extern "C" unsigned char g_flag_009738a1;

// INFERRED: thiscall thunk; loads the member at +4 into ecx and tail-calls 0x00478450.
// INFERRED: the callee takes no stack arguments and the return type is int.

struct Fn006764a0Obj
{
	void* unknown0;
	void* inner; // +4
};

// INFERRED: class unknown; getter returns dword at +0x7c
struct Fn004781b0Obj
{
	char pad[0x7c];
	int value;
};

// INFERRED: unknown class; the function is a plain getter for the dword at offset 0x74.
struct Fn_004781d0_Class
{
	char pad[0x74];
	int value;
};

// INFERRED: unnamed getter of the dword at offset 0x78; class unknown, use opaque struct.
struct Fn004781e0Self
{
	char pad[0x78];
	int value;
};

// INFERRED: class layout unknown; only touched fields declared via offsets.
struct GLState
{
	char pad0[0x70];
	int counterA; // 0x70
	char pad1[0x04];
	int counterB; // 0x78
	char pad2[0x45c - 0x7c];
	float color[3]; // 0x45c..0x464
};

// INFERRED: global GL material cache (ambient-ish vec4) at 0x96f024
extern float g_materialCache[4];

extern "C" void __stdcall glMaterialfv(unsigned int face, unsigned int pname, const float* params);

#include "v8datamodel/JointInstance.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sMotor>();

namespace G3D
{
	struct CoordinateFrame;

	class GLight
	{
	public:
		float position[4];      // 0x00
		float spotDirection[3]; // 0x10
		double spotCutoff;      // 0x20
		double attenuation[3];  // 0x28, 0x30, 0x38
		Color3 color;           // 0x40
		bool enabled;           // 0x4c
		bool specular;          // 0x4d
		bool diffuse;           // 0x4e
		// sizeof == 0x50

		bool operator!=(const GLight& other) const;
		GLight& operator=(const GLight& other);
	};

	int glGetInteger(unsigned int which);
	void glLoadMatrix(const CoordinateFrame& cf);
} // namespace G3D

extern "C"
{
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

#pragma optimize("g", off)

struct VAR
{
	void m();
};

extern VAR g_00973960; // INFERRED: global VAR instance at 0x973960
extern "C" int __cdecl atexit(void(__cdecl*)(void));
extern "C" void fn_007fc6a0(void); // INFERRED: atexit destructor stub

extern "C" void fn_007f2760()
{
	g_00973960.m(); // INFERRED: stands in for G3D::VAR::VAR() on the global
	atexit(fn_007fc6a0);
}

#pragma optimize("g", off)

// INFERRED: Member declaration aliases the native VAR constructor.
namespace G3D
{
	struct VARCtor
	{
		void construct();
	};
}

#pragma comment(linker, "/alternatename:?construct@VARCtor@G3D@@QAEXXZ=??0VAR@G3D@@QAE@XZ")

extern "C" G3D::VARCtor g_009738d0;
extern "C" void __cdecl fn_007fc680();
extern "C" int __cdecl atexit(void(__cdecl*)());

extern "C" void __cdecl fn_007f2720()
{
	g_009738d0.construct();
	atexit(fn_007fc680);
}

#pragma optimize("g", off)

namespace G3D
{
	struct VAR
	{
		VAR();
		char pad[1];
	};
}

// INFERRED: global static VAR object constructed at startup, destructor registered via atexit
G3D::VAR g_00973940;
extern "C" void fn_007fc690(void);
extern "C" int __cdecl atexit(void(__cdecl* f)(void));

extern "C" void fn_007f2740(void)
{
	g_00973940.VAR::VAR();
	atexit(fn_007fc690);
}
