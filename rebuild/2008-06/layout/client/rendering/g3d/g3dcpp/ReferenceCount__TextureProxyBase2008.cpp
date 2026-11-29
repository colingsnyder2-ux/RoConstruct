// =============================================================================
// ReferenceCount__TextureProxyBase2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/ReferenceCount__TextureProxyBase2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/TextureProxy2008.h"

namespace RBX
{
	TextureProxyBase::TextureProxyBase()
		: intProperty(1),
		  floatProperty(1.0f)
	{
	}

	void TextureProxyBase::setIntProperty(int value)
	{
		intProperty = value;
	}

	int TextureProxyBase::getIntProperty() const
	{
		return intProperty;
	}

	void TextureProxyBase::setFloatProperty(float value)
	{
		floatProperty = value;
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

template class G3D::ReferenceCountedPointer<RBX::RenderNew::TextureProxy>;
