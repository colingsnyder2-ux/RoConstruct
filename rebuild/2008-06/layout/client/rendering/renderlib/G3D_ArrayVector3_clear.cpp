// =============================================================================
// G3D_ArrayVector3_clear.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/G3D_ArrayVector3_clear.cpp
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

#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"   // completes RenderBase::MaterialBase (needs the Ogre 1.4.5 client headers)
#include <GLG3D/RenderDevice.h>
#include <GLG3D/VARArea.h>
#include "RenderLib/TextureProxy2008.h"

template void G3D::RenderDevice::sendIndices<unsigned short>(G3D::RenderDevice::Primitive,
                                                             const G3D::Array<unsigned short>&);

namespace RBX { extern int renderMode; }   // 00942ec4
namespace RBX { namespace RenderBase {
MaterialBase* createMaterial()
{
	if (renderMode == 0)
		return new RenderNew::Material();
	else if (renderMode == 1)
		return new Render::Material();
	else
		throw std::exception("Invalid factory type");
}
} }

// 1 -> Render, otherwise std::exception("Invalid factory type"), string 0082d0a0). INFERRED: descriptive names, the ones

RBX::TextureProxyBase* createPartTexture(G3D::TextureManager* textureManager, const std::string& filename, bool tiled)
{
	if (RBX::renderMode == 0)
		return new RBX::RenderNew::TextureProxy(*textureManager, filename, tiled);
	else if (RBX::renderMode == 1)
		return new RBX::Render::TextureProxy(*textureManager, filename, tiled);
	else
		throw std::exception("Invalid factory type");
}

RBX::TextureProxyBase* createStripTexture(G3D::TextureManager* textureManager, const std::string& filename)
{
	if (RBX::renderMode == 0)
		return new RBX::RenderNew::MegaTextureProxy(*textureManager, filename);
	else if (RBX::renderMode == 1)
		return new RBX::Render::MegaTextureProxy(*textureManager, filename);
	else
		throw std::exception("Invalid factory type");
}

template void G3D::Array<G3D::Vector3>::clear();
template void G3D::Array<unsigned int>::clear();
template void G3D::Array<unsigned short>::clear();
template G3D::Array<G3D::Vector2>::Array();
template G3D::Array<G3D::MeshAlg::Edge>::~Array();
template G3D::Array<G3D::MeshAlg::Face>::~Array();
template G3D::VAR::VAR(const G3D::Array<G3D::Vector2>&, G3D::VARAreaRef);
