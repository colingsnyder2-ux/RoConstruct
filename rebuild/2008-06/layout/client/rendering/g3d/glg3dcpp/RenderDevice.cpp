// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the disassembly reads [ebp+8] and [ebp+0xc], so this is a cdecl
// function taking two stack arguments (an object and a RenderDevice*),
// even though the task header says 0 stack dwords.
// INFERRED: all types below are file-local stand-ins, since no headers were shown.
struct RenderDeviceOpaque;
struct IndexHolder;

extern "C" unsigned int __fastcall fn_00442cd0(void* list, int unusedEdx);

extern "C" void __fastcall fn_005029c0(RenderDeviceOpaque* rd, int unusedEdx, int primitive, void* indexArray);

// INFERRED: global byte flag at 0x009738a1 (a skip/disable flag)
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00548fe0(IndexHolder* self, RenderDeviceOpaque* rd)
{
	if (g_flag_009738a1)
		return;
	if (!self)
		return;

	char* base = reinterpret_cast<char*>(self);
	int count = (int)fn_00442cd0(base + 0xc, 0);
	if (count > 0)
	{
		fn_005029c0(rd, 0, *reinterpret_cast<int*>(base + 0x18), base + 0xc);
	}
}

// INFERRED: thiscall thunk; loads the member at +4 into ecx and tail-calls 0x00478450.
// INFERRED: the callee takes no stack arguments and the return type is int.
extern "C" int __fastcall fn_00478450(void* self, int unusedEdx);

struct Fn006764a0Obj
{
	void* unknown0;
	void* inner; // +4
};

extern "C" int __fastcall fn_006764a0(Fn006764a0Obj* self, int unusedEdx)
{
	return fn_00478450(self->inner, unusedEdx);
}

// INFERRED: class unknown; getter returns dword at +0x7c
struct Fn004781b0Obj
{
	char pad[0x7c];
	int value;
};

extern "C" int __fastcall fn_004781b0(Fn004781b0Obj* self, int unusedEdx)
{
	return self->value;
}

// INFERRED: unknown class; the function is a plain getter for the dword at offset 0x74.
struct Fn_004781d0_Class
{
	char pad[0x74];
	int value;
};

extern "C" int __fastcall fn_004781d0(Fn_004781d0_Class* self, int unusedEdx)
{
	return self->value;
}

// INFERRED: unnamed getter of the dword at offset 0x78; class unknown, use opaque struct.
struct Fn004781e0Self
{
	char pad[0x78];
	int value;
};

extern "C" int __fastcall fn_004781e0(Fn004781e0Self* self, int unusedEdx)
{
	return self->value;
}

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

extern "C" void __fastcall fn_00476a70(GLState* self, int unusedEdx, const float* v)
{
	self->counterB++;
	if (v[0] != self->color[0] || v[1] != self->color[1] || v[2] != self->color[2])
	{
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

extern "C" void __fastcall fn_00478a00(void* selfv, int unusedEdx, int i, const GLight* light)
{
	char* self = (char*)selfv;

	++*(int*)(self + 0x78);
	unsigned int gi = 0x4000 + i;

	if (light == 0)
	{
		if (self[i + 0x3a0])
		{
			self[i + 0x3a0] = 0;
			self[0x3bd] = 1;
			glDisable(gi);
		}
		++*(int*)(self + 0x70);
		return;
	}

	if (!self[i + 0x3a0])
	{
		glEnable(gi);
		self[i + 0x3a0] = 1;
		self[0x3bd] = 1;
	}

	GLight* stored = (GLight*)(self + 0x120 + i * 0x50);
	if (*stored != *light)
	{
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
