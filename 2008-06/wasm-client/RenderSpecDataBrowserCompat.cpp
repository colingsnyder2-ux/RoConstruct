// Browser: RBX::Render::SpecData::SpecData() (the hardware-spec record the client reports). The native
// RenderSpecData.cpp reads the Windows registry, rdtsc-times a Sleep loop under SEH and calls GetSystemMetrics /
// GlobalMemoryStatus; none exist in wasm. Same fields, filled from what the browser exposes: the current WebGL
// context (shader model, vendor, renderer), navigator.hardwareConcurrency, navigator.deviceMemory and the screen size.
#include "RenderLib/Profiler.h"
#include <emscripten.h>
#include <emscripten/html5.h>
#include <GLES2/gl2.h>
#include <string>

namespace RBX
{
	namespace Render
	{
		static bool haveContext()
		{
			return emscripten_webgl_get_current_context() != 0;
		}

		static std::string glString(GLenum name)
		{
			const GLubyte* s = haveContext() ? glGetString(name) : 0;
			return s ? std::string((const char*)s) : std::string("?");
		}

		// WebGL (GLSL ES) is at least the shader model 2.0 class the client's getShaderModel() returns; 0 without a context.
		static float getShaderModel()
		{
			return haveContext() ? 2.0f : 0.0f;
		}

		static int getCPUCount()
		{
			return EM_ASM_INT({ return (typeof navigator !== 'undefined' && navigator.hardwareConcurrency) || 1; });
		}

		static int getRamMegabytes()
		{
			// navigator.deviceMemory is in GB and capped by the browser; fall back to the wasm heap ceiling.
			return EM_ASM_INT({
				return (typeof navigator !== 'undefined' && navigator.deviceMemory) ? navigator.deviceMemory * 1024 : 2048;
			});
		}

		static std::string getMaxRes()
		{
			int w = EM_ASM_INT({ return (typeof screen !== 'undefined' && screen.width) || 0; });
			int h = EM_ASM_INT({ return (typeof screen !== 'undefined' && screen.height) || 0; });
			return std::to_string(w) + "x" + std::to_string(h);
		}

		static std::string getCPUMake()
		{
			return "Browser (WebAssembly)";
		}

		SpecData::SpecData()
			: shaderModel(getShaderModel()),
			  videoMemory(0),	// WebGL does not expose video memory
			  CPUSpeed(0),	// nor the clock speed; 0 = unknown
			  CPUCount(getCPUCount()),
			  glVendor(glString(GL_VENDOR)),
			  gfxcard(glString(GL_RENDERER)),
			  cpu(getCPUMake()),
			  ram(getRamMegabytes()),
			  resolution(getMaxRes())
		{
		}
	}
}
