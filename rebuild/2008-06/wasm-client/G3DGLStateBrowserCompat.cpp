// Browser: the glg3d members the RenderLib code reaches that need no desktop-only GL (the whole glg3d unit set does not
// build on gl4es: GLCaps.cpp / RenderDevice.cpp use GLX, NV and ATI extension entry points).
//
//  - GLCaps::supports(extension): native G3DGLCaps.cpp looks the name up in extensionSet, which GLCaps::loadExtensions fills
//    from glGetString(GL_EXTENSIONS). Nothing calls that here, so the same string is read from the current context on first use.
//  - Shader::supportsPixelShaders: native G3DShader.cpp tests the three cached ARB flags; the same three extensions are
//    asked of the context.
//  - RenderDevice::setShininess / setSpecularCoefficient: bodies of native G3DRenderDevice.cpp (state cache + glMaterial).
#include <set>
#include <string>
#include <sstream>
#include "GLG3D/GLCaps.h"
#include "GLG3D/Shader.h"
#include "GLG3D/RenderDevice.h"

namespace G3D
{
	static const std::set<std::string>& contextExtensions()
	{
		static std::set<std::string> extensions;
		static bool loaded = false;
		if (!loaded)
		{
			const char* s = (const char*)glGetString(GL_EXTENSIONS);
			if (s)
			{
				std::istringstream in(s);
				std::string name;
				while (in >> name)
					extensions.insert(name);
				loaded = true;	// retry while no context is current (glGetString returns NULL)
			}
		}
		return extensions;
	}

	bool GLCaps::supports(const std::string& extension)
	{
		return contextExtensions().count(extension) != 0;
	}

	bool Shader::supportsPixelShaders()
	{
		return GLCaps::supports("GL_ARB_shader_objects") &&
			GLCaps::supports("GL_ARB_shading_language_100") &&
			GLCaps::supports("GL_ARB_fragment_shader");
	}

	void RenderDevice::setSpecularCoefficient(const Color3& c)
	{
		minStateChange();
		if (state.specular != c)
		{
			state.specular = c;

			static float spec[4];
			spec[0] = c[0];
			spec[1] = c[1];
			spec[2] = c[2];
			spec[3] = 1.0f;

			glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
			minGLStateChange();
		}
	}

	void RenderDevice::setSpecularCoefficient(float s)
	{
		setSpecularCoefficient(s * Color3::white());
	}

	void RenderDevice::setShininess(float s)
	{
		minStateChange();
		if (state.shininess != s)
		{
			state.shininess = s;
			glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, s);
			minGLStateChange();
		}
	}
}
