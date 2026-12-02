// =============================================================================
// Profiler__AppUnit500Profiler.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Profiler__AppUnit500Profiler.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "AppUnit500/RenderSpecData.h"
#include <GLG3D/GLCaps.h>
#include <GLG3D/DXCaps.h>
#include <G3D/RegistryUtil.h>
#include <G3D/format.h>
#include <boost/lexical_cast.hpp>
#include <windows.h>

namespace RBX
{
	namespace Render
	{
		bool SpecData::glLoaded = false;

		static float getShaderModel()
		{
			if ((G3D::GLCaps::supports_GL_ARB_fragment_shader() && G3D::GLCaps::supports_GL_ARB_vertex_shader()) ||
				(G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100()))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_fragment_shader") || G3D::GLCaps::supports("GL_NV_fragement_program"))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_texture_env_combine3") || G3D::GLCaps::supports("GL_NV_texture_shader3"))
				return 1.4f;

			if (G3D::GLCaps::supports("GL_NV_register_combiners"))
				return 1.2f;

			return 1.0f;
		}

		G3D::int64 GetCyclesDifference(DELAY_FUNC DelayFunction, unsigned uiParameter)
		{
			unsigned t0Hi, t0Lo;
			unsigned t1Hi, t1Lo;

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

		void Delay(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			QueryPerformanceCounter(&StartCounter);

			do
			{
				QueryPerformanceCounter(&EndCounter);
			}
			while (EndCounter.QuadPart - StartCounter.QuadPart < x);
		}

		void DelayOverhead(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			QueryPerformanceCounter(&StartCounter);

			do
			{
				QueryPerformanceCounter(&EndCounter);
			}
			while (EndCounter.QuadPart - StartCounter.QuadPart == x);
		}

		std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString", cpu_name))
				return cpu_name;
			else
				return "?";
		}

		static int getCPUCount()
		{
			int count = 0;
			while (true)
			{
				std::string key = G3D::format("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\%d", count);
				if (!G3D::RegistryUtil::keyExists(key))
					break;
				++count;
			}
			return count;
		}

		int getCPUSpeed()
		{
			G3D::int32 speed;

			if (G3D::RegistryUtil::readInt32("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz", speed))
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

			total -= overhead;
			total /= repetitions;
			total /= mSecPerRepetition;
			total /= 1000;

			if (total < 100 || total > 50000)
				total = 1400;

			return (int)total;
		}

		std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width);
			std::string h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}

		static int getTotalRAM()
		{
			MEMORYSTATUS memoryStatus;
			GlobalMemoryStatus(&memoryStatus);

			return memoryStatus.dwTotalPhys;
		}

		SpecData::SpecData()
			: shaderModel(glLoaded ? getShaderModel() : 0.0f),
			  videoMemory(G3D::DXCaps::videoMemorySize() / (1 << 20)),
			  CPUSpeed(getCPUSpeed()),
			  cpuCount(getCPUCount()),
			  glVendor(glLoaded ? G3D::GLCaps::vendor() : "?"),
			  gfxcard(glLoaded ? G3D::GLCaps::renderer() : "?"),
			  cpu(getCPUMake()),
			  ram(getTotalRAM() / (1 << 20)),
			  resolution(getMaxRes())
		{
		}
	}
}
