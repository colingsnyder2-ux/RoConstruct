// =============================================================================
// TextureProxyBase.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/TextureProxyBase.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "RenderLib/TextureProxy2008.h"
#include "RbxGraphics/TextureProxyBase2008.h"
#include "util/Name.h"

namespace RBX
{
	TextureProxyBase::TextureProxyBase()
		: intProperty(1),
		floatProperty(1.0f)
	{
	}

	int TextureProxyBase::getIntProperty() const
	{
		return intProperty;
	}

	float TextureProxyBase::getFloatProperty() const
	{
		return floatProperty;
	}

	namespace Render
	{
		TextureProxy::TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled)
			: loaded(false),
			textureManager(&textureManager),
			tiled(tiled)
		{
			this->filename = filename;
		}
	}

	namespace RenderNew
	{
		TextureProxy::TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled)
			: loaded(false),
			textureManager(&textureManager),
			tiled(tiled)
		{
			this->filename = filename;
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class G3D::ReferenceCountedPointer<RBX::RenderNew::TextureProxy>;

// ---- merged from TextureProxyBase_setIntProperty_setFloatProperty.cpp ----
#pragma optimize("", off)
void RBX::TextureProxyBase::setIntProperty(int v)
{
    intProperty = v;
}

#pragma optimize("", off)
void RBX::TextureProxyBase::setFloatProperty(float value)
{
    floatProperty = value;
}

#pragma optimize("", off)
#pragma optimize("", on)
