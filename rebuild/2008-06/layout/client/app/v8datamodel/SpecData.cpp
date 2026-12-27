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
TYPEDESC(g_00931434, ".?AW4GraphicsMode@CRenderSettings@@")
TYPEDESC(g_0093cd10,
    ".?AV?$bind_t@XV?$mf1@XVPhysicsSender@Network@RBX@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@V?$list2@V?$value@PAVPhysicsSender@Network@RBX@@@_bi@boost@@V?$arg@$00@3@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0092e9b8,
    ".?AV?$bind_t@XV?$mf0@XVBinder@CLuaHtmlView@@@_mfi@boost@@V?$list1@V?$value@V?$shared_ptr@VBinder@CLuaHtmlView@@@boost@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_009452c4, ".?AW4AssertAction@Debugable@RBX@@")

extern "C" const int g_00849e6c = -308; // 0x849e6c .rdata
extern "C" const int g_00846144 = -4;   // 0x846144 .rdata
char g_0082e380[] = "IgnoreAssert";  // mangled ?g_0082e380@@3PADA
char g_0082e390[] = "CrashOnAssert"; // mangled ?g_0082e390@@3PADA
char g_0082e3a0[] = "AssertAction";  // mangled ?g_0082e3a0@@3PADA

namespace RBX
{
	char sDoubleValue[] = "NumberValue";
} // ?sDoubleValue@RBX@@3PADA

// dedup (ss): g_00856018 is the 16-word table defined in OneBuildDataGaps_dz4_noatl.obj (the link already binds it there)
// 0x8164c8: unnamed target, a 16-byte GUID (neighbours at 0x8164b8 are GUIDs)
extern "C" const GUID g_008164c8 = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
