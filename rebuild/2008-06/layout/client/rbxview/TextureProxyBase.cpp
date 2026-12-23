// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
