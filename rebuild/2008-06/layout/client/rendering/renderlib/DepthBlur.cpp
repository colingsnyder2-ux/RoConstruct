// =============================================================================
// DepthBlur.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/DepthBlur.cpp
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

#include "AppUnit504/RenderEffects.h"
#include <GLG3D/Draw.h>
#include <GLG3D/GLCaps.h>

namespace RBX {
namespace Render {
void DepthBlur::allocateTextures(const G3D::Rect2D& screenRect)
{
	if (!depth.isNull() && depth->vector2Bounds() == screenRect.wh()) {
		return;
	}

	depth = G3D::Texture::createEmpty(
		"Depth Buffer",
		(int) screenRect.width(),
		(int) screenRect.height(),
		G3D::TextureFormat::depth(0),
		G3D::Texture::DIM_2D_NPOT,
		G3D::Texture::Settings::video()
	);

	color = G3D::Texture::createEmpty(
		"Color Buffer",
		(int) screenRect.width(),
		(int) screenRect.height(),
		G3D::TextureFormat::RGB8,
		G3D::Texture::DIM_2D_NPOT,
		G3D::Texture::Settings::video()
	);

	shader->args.set("depth", depth);
	shader->args.set("color", color);
}


void DepthBlur::apply(G3D::RenderDevice* rd)
		{
			if (!shader.isNull())
			{
				rd->push2D();

				G3D::Rect2D screenRect = rd->getViewport();

				allocateTextures(screenRect);

				depth->copyFromScreen(screenRect, true);
				color->copyFromScreen(screenRect, true);

				rd->setShader(shader);

				G3D::Draw::fastRect2D(screenRect, rd, G3D::Color4(G3D::Color3::white(), 1));

				rd->pop2D();
			}
		}
}
}

// 2008-06 native EffectSettings static accessors (inactive).
#include <memory>

namespace RBX
{
	namespace Render
	{
		G3D::ToneMap* EffectSettings::getToneMap()
		{
			static std::auto_ptr<G3D::ToneMap> toneMap(new G3D::ToneMap());
			return toneMap.get();
		}

		DepthBlur* EffectSettings::getDepthBlur()
		{
			static std::auto_ptr<DepthBlur> depthBlur(new DepthBlur());
			return depthBlur.get();
		}
	}
}
