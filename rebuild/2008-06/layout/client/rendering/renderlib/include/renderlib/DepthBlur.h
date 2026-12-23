// =============================================================================
// DepthBlur.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/include/renderlib/DepthBlur.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include <G3D/Rect2D.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/Shader.h>
#include <GLG3D/Texture.h>

namespace RBX
{
	namespace Render
	{
		class DepthBlur
		{
		private:
			G3D::ReferenceCountedPointer<G3D::Shader> shader;
			G3D::ReferenceCountedPointer<G3D::Texture> depth;
			G3D::ReferenceCountedPointer<G3D::Texture> color;
		private:
			void allocateTextures(const G3D::Rect2D& screenRect);
		public:
			//DepthBlur(const DepthBlur&);
			DepthBlur();

			void apply(G3D::RenderDevice* rd);

			~DepthBlur();
			//DepthBlur& operator=(const DepthBlur&);
		};
	}
}
