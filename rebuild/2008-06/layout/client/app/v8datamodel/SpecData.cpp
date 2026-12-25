// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/Profiler.h"
#include <GLG3D/GLCaps.h>
#include <GLG3D/DXCaps.h>
#include <G3D/RegistryUtil.h>
#include <boost/lexical_cast.hpp>
#include <windows.h>
#include "v8datamodel/Workspace.h"

namespace RBX
{
	namespace Render
	{
		static float getShaderModel()
		{
			if ((G3D::GLCaps::supports_GL_ARB_fragment_shader() && G3D::GLCaps::supports_GL_ARB_vertex_shader()) ||
			    (G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100()))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_fragment_shader") ||
			    G3D::GLCaps::supports("GL_NV_fragement_program")) // yes, this is a typo. crazy, right?
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_texture_env_combine3") || G3D::GLCaps::supports("GL_NV_texture_shader3"))
				return 1.4f;

			if (G3D::GLCaps::supports("GL_NV_register_combiners"))
				return 1.2f;

			return 1.0f;
		}

		typedef void (*DELAY_FUNC)(unsigned uiMS);

		static G3D::int64 GetCyclesDifference(DELAY_FUNC DelayFunction, unsigned uiParameter)
		{
			unsigned t0Hi, t0Lo;
			unsigned t1Hi, t1Lo;

			// Calculate the frequency of the CPU instructions.
			__try
			{
				__asm
				{
					rdtsc
						mov esi, eax
						mov edi, edx

						push uiParameter
						call DelayFunction

						pop ebx

						rdtsc
						mov t1Hi, edx
						mov t1Lo, eax
						mov t0Hi, edi
						mov t0Lo, esi
				}
			}
			__except (1)
			{
				return 0;
			}

			return ((G3D::int64)t1Hi * 0x100000000 + t1Lo) - (((G3D::int64)t0Hi << 32) + t0Lo);
		}

		static void Delay(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			// Get the frequency of the high performance counter.
			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			// Get the starting position of the counter.
			QueryPerformanceCounter(&StartCounter);

			do
			{
				// Get the ending position of the counter.
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart < x);
		}

		static void DelayOverhead(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			// Get the frequency of the high performance counter.
			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			// Get the starting position of the counter.
			QueryPerformanceCounter(&StartCounter);

			do
			{
				// Get the ending position of the counter.
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart == x);
		}

		static int getCPUSpeed()
		{
			G3D::int32 speed;

			// TODO: wrong version of RegistryUtil
			// this is actually RegistryUtil::read32bitNumber, the function was renamed to readInt32 in a later G3D commit
			if (G3D::RegistryUtil::readInt32(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz", speed))
			{
				if (speed > 300)
					return speed;
			}

			unsigned repetitions = 2;
			unsigned mSecPerRepetition = 50;
			G3D::int64 total = 0;
			G3D::int64 overhead = 0;

			for (unsigned i = 0; i < repetitions; i++)
			{
				total += GetCyclesDifference(&Delay, mSecPerRepetition);
				overhead += GetCyclesDifference(&DelayOverhead, mSecPerRepetition);
			}

			// Calculate the MHz speed.
			total -= overhead;
			total /= repetitions;
			total /= mSecPerRepetition;
			total /= 1000;

			if (total < 100 || total > 50000)
				total = 1400;

			return total;
		}

		static std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
			        cpu_name))
				return cpu_name;
			else
				return "?";
		}

		static std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width);
			std::string h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}

		static int inline_getTotalRAM()
		{
			MEMORYSTATUS memoryStatus;
			GlobalMemoryStatus(&memoryStatus);

			return memoryStatus.dwTotalPhys;
		}

		static int getCPUCount()
		{
			int count = 0;
			for (;;)
			{
				std::string path =
				    G3D::format("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\%d", count);
				if (!G3D::RegistryUtil::keyExists(path))
					break;
				++count;
			}
			return count;
		}

		SpecData::SpecData()
		    : shaderModel(glLoaded ? getShaderModel() : 0.0f),
		      videoMemory(G3D::DXCaps::videoMemorySize() / (1 << 20)),
		      glVendor(glLoaded ? G3D::GLCaps::vendor() : "?"),
		      gfxcard(glLoaded ? G3D::GLCaps::renderer() : "?"),
		      CPUSpeed(getCPUSpeed()),
		      CPUCount(getCPUCount()),
		      cpu(getCPUMake()),
		      ram(inline_getTotalRAM() / (1 << 20)),
		      resolution(getMaxRes())
		{
		}

	}
}

// type_info vftable (exe 0x850180, defined by the CRT in our link) - symbol alias, address-of used as the vptr
extern "C" const char vt_type_info[];
#pragma comment(linker, "/alternatename:_vt_type_info=??_7type_info@@6B@")

template<int N>
struct TD
{
	const void* vptr;
	void* spare;
	char name[N];
};

#define TYPEDESC(sym, s) extern "C" TD<sizeof(s)> sym = {vt_type_info, 0, s};

TYPEDESC(g_00944430,
    ".?AV?$bind_t@XP6AXW4RequestResult@ContentProvider@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$function@$$A6AXW4RequestResult@ContentProvider@RBX@@V?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@ZV?$list3@V?$arg@$00@boost@@V?$arg@$01@2@V?$value@V?$function@$$A6AXW4RequestResult@ContentProvider@RBX@@V?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@_bi@2@@_bi@7@@_bi@boost@@")
TYPEDESC(g_0094b7c8,
    ".?AV?$bind_t@MV?$cmf0@MVWorld@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorld@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094b840,
    ".?AV?$bind_t@NV?$cmf0@NVRunService@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVRunService@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094b8c8,
    ".?AV?$bind_t@HV?$cmf0@HVWorld@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorld@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094ba80,
    ".?AV?$bind_t@NV?$cmf0@NVWorkspace@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorkspace@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0092c2d0, ".?AVFunctionRef@Lua@RBX@@")
TYPEDESC(g_00946364, ".?AVVector3@G3D@@")
TYPEDESC(g_0092ac4c, ".?AVClass@Metadata@Reflection@RBX@@")
TYPEDESC(g_00931034, ".?AVVector2int16@G3D@@")
TYPEDESC(g_00944328,
    ".?AV?$bind_t@W4work_result@worker_thread@RBX@@V?$mf0@W4work_result@worker_thread@RBX@@VContentProvider@3@@_mfi@boost@@V?$list1@V?$value@PAVContentProvider@RBX@@@_bi@boost@@@_bi@6@@_bi@boost@@")
TYPEDESC(g_009452a0, ".?AW4EThrottle@World@RBX@@")
TYPEDESC(g_00931434, ".?AW4GraphicsMode@CRenderSettings@@")
TYPEDESC(g_0094ab60, ".?AW4FormFactor@PartInstance@RBX@@")
TYPEDESC(g_0092bef8, ".?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@")
TYPEDESC(g_00950f1c, ".?AVProfilingItem@@")
TYPEDESC(g_00949c78, ".?AVTextureId@RBX@@")
TYPEDESC(g_00945270, ".?AW4ErrorReporting@DebugSettings@RBX@@")
TYPEDESC(g_009463a4, ".?AVColor3@G3D@@")
TYPEDESC(g_0092e8a0, ".?AVDataModel@RBX@@")
TYPEDESC(g_0093cd10,
    ".?AV?$bind_t@XV?$mf1@XVPhysicsSender@Network@RBX@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@V?$list2@V?$value@PAVPhysicsSender@Network@RBX@@@_bi@boost@@V?$arg@$00@3@@_bi@3@@_bi@boost@@")
TYPEDESC(g_00940d7c, ".?AV?$function@$$A6AX_N@ZV?$allocator@X@std@@@boost@@")
TYPEDESC(g_0092e9b8,
    ".?AV?$bind_t@XV?$mf0@XVBinder@CLuaHtmlView@@@_mfi@boost@@V?$list1@V?$value@V?$shared_ptr@VBinder@CLuaHtmlView@@@boost@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_009291fc, ".?AVDescribedBase@Reflection@RBX@@")
TYPEDESC(g_0092907c, ".?AVInstance@RBX@@")
TYPEDESC(g_0092ac78, ".?AVMember@Metadata@Reflection@RBX@@")
TYPEDESC(g_00946340, ".?AUTuple@Reflection@RBX@@")
TYPEDESC(g_00935980, ".?AV?$shared_ptr@VInstance@RBX@@@boost@@")
TYPEDESC(g_0094b940,
    ".?AV?$bind_t@HV?$cmf1@HVWorld@RBX@@W4MetricType@IWorldStage@2@@_mfi@boost@@V?$list2@V?$value@PBVWorld@RBX@@@_bi@boost@@V?$value@W4MetricType@IWorldStage@RBX@@@23@@_bi@3@@_bi@boost@@")
TYPEDESC(g_00951950, ".?AVBackpackItem@RBX@@")
TYPEDESC(g_00937c18, ".?AVPlayers@Network@RBX@@")
TYPEDESC(g_0093a8e0, ".?AW4PhysicsSendMethod@NetworkSettings@RBX@@")
TYPEDESC(g_00929614, ".X")
TYPEDESC(g_0093a918, ".?AW4PhysicsReceiveMethod@NetworkSettings@RBX@@")
TYPEDESC(g_00946380, ".?AVCoordinateFrame@G3D@@")
TYPEDESC(g_00937010, ".?AV?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@")
TYPEDESC(g_009452c4, ".?AW4AssertAction@Debugable@RBX@@")

extern "C" const int g_00849e6c = -308; // 0x849e6c .rdata
extern "C" const int g_00846144 = -4;   // 0x846144 .rdata
extern "C" const float g_00827278 = 1.2f;
extern "C" const float g_00827298 = 1.4f;
extern "C" const float g_0082740c = -0.4f; // exe bytes becccccd = -0.4f (an earlier note said -0.1f)
extern "C" const float g_0081c3b8 = -1.0f;
extern "C" const char g_0082e320[] = "DontReport";
extern "C" const char g_0082e32c[] = "ErrorReporting";
char g_0082e380[] = "IgnoreAssert";  // mangled ?g_0082e380@@3PADA
char g_0082e390[] = "CrashOnAssert"; // mangled ?g_0082e390@@3PADA
char g_0082e3a0[] = "AssertAction";  // mangled ?g_0082e3a0@@3PADA
char g_0084d688[] =
    "material sparkle/sparkleMatl\n{\n\ttechnique\n\t{\n\t\tpass\n\t\t{\n\t\t\tlighting off\n\t\t\tdepth_write off\n\t\t\tscene_blend add\n\n\t\t\ttexture_unit\n\t\t\t{\n\t\t\t\ttexture sparkle.png\n\t\t\t\tcolour_op modulate\n\t\t\t}\n\t\t}\n\t}\n}\n"; // mangled ?g_0084d688@@3PADA

namespace RBX
{
	char sDoubleValue[] = "NumberValue";
} // ?sDoubleValue@RBX@@3PADA

// ---- data pointers
// dedup (ss): g_00856018 is the 16-word table defined in OneBuildDataGaps_dz4_noatl.obj (the link already binds it there)
extern "C" const char* g_0080add8 = "AppID";          // -> 0x80ad60 ??_C@_05PDIKPLII@AppID?$AA@
extern "C" const char* g_0081a8c8 = "CScintillaView"; // -> 0x81a8b8 ??_C@_0P@HECHGHPC@CScintillaView?$AA@
// 0x8164c8: unnamed target, a 16-byte GUID (neighbours at 0x8164b8 are GUIDs)
extern "C" const GUID g_008164c8 = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern "C" const GUID* g_00928bd8 = &g_008164c8;

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C"
{
ClassDescriptor& fn_0040ad20();
ClassDescriptor& fn_0040ad80();
ClassDescriptor& fn_0045dc70();
ClassDescriptor& fn_00556430();
ClassDescriptor& fn_00585090();
ClassDescriptor& fn_00585100();
ClassDescriptor& fn_005ad200();
ClassDescriptor& fn_005c95e0();
ClassDescriptor& fn_005cd590();

ClassDescriptor& fn_0040ad80()
{
	static ClassDescriptor d(fn_0040ad20(), "Instance");
	return d;
}

ClassDescriptor& fn_0045dc70()
{
	static ClassDescriptor d(fn_0040ad80(), "StatsItem");
	return d;
}

ClassDescriptor& fn_00556430()
{
	static ClassDescriptor d(fn_0040ad80(), "RunService");
	return d;
}

ClassDescriptor& fn_00585090()
{
	static ClassDescriptor d(fn_0040ad80(), "PVInstance");
	return d;
}

ClassDescriptor& fn_00585100()
{
	static ClassDescriptor d(fn_00585090(), "Model");
	return d;
}

ClassDescriptor& fn_005ad200()
{
	static ClassDescriptor d(fn_0040ad80(), "ScriptContext");
	return d;
}

ClassDescriptor& fn_005c95e0()
{
	static ClassDescriptor d(fn_0045dc70(), "ProfilingItem");
	return d;
}

ClassDescriptor& fn_005cd590()
{
	static ClassDescriptor d(fn_0040ad80(), "Camera");
	return d;
}
}
#pragma float_control(pop)

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct LaneDummy
{
	~LaneDummy();
	void g();
};

LaneDummy::~LaneDummy() {}

void LaneDummy::g() {}
#pragma float_control(pop)
