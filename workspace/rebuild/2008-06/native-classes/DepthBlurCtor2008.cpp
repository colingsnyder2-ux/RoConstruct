// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// dla 2026-12-13 (inactive): 2008-06 native RBX::Render::DepthBlur::DepthBlur (00507740): the row the link took from the rbxgs RenderLib/DepthBlur.cpp member 00507740.obj of pre5961_pre5871_unplaced.lib (apply/allocateTextures come from the layout DepthBlur.cpp obj). Body: rbxgs DepthBlur.cpp; byte-identical to that member (shader string included).
#include "AppUnit504/RenderEffects.h"
#include <GLG3D/GLCaps.h>

namespace RBX
{
	namespace Render
	{
		DepthBlur::DepthBlur()
		{
			if (G3D::GLCaps::supports_GL_ARB_shader_objects() &&
				G3D::GLCaps::supports_GL_ARB_shading_language_100() &&
				G3D::GLCaps::supports_GL_EXT_texture_rectangle())
			{
				shader = G3D::Shader::fromStrings(
					"", 
					STR(
					uniform sampler2D depth; 
					uniform sampler2D color; 
					void main(void) { 
						float d = texture2D(depth, gl_TexCoord[0].xy).r; 
						float b = max(0.0, d - 0.99) * 100.0; 
						vec2 s = g3d_sampler2DInvSize(color) * b * 2.0; 
						vec3 c0 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, s.y)).rgb; 
						vec3 c1 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, s.y)).rgb; 
						vec3 c2 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, -s.y)).rgb; 
						vec3 c3 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, -s.y)).rgb; 
						vec3 c4 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, s.y)).rgb; 
						vec3 c5 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, 0)).rgb; 
						vec3 c6 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, -s.y)).rgb; 
						vec3 c7 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, 0)).rgb; 
						vec3 c8 = texture2D(color, gl_TexCoord[0].xy).rgb; 
						gl_FragColor.rgb = (c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8) / 9.0; 
						gl_FragColor.a = 1.0; 
					}
					)
				);

				shader->setPreserveState(false);
			}
		}
	}
}
