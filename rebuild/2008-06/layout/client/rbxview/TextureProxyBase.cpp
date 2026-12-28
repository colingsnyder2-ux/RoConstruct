// TextureProxyBase.cpp
// Factory that picks new or legacy renderer materials and texture proxies.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/TextureProxy2008.h"
#include "RenderLib/Material2008.h" // completes RenderBase::MaterialBase (needs the Ogre 1.4.5 client headers)
#include "rbxview/TextureProxyFactory.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "RenderLib/RenderSceneRender2008.h"
#include "GlobalSettingsValues.h"

namespace RBX
{
	TextureProxyBase::TextureProxyBase() : intProperty(1), floatProperty(1.0f) {}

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

	template class G3D::ReferenceCountedPointer<RenderNew::TextureProxy>;

	void TextureProxyBase::setIntProperty(int v)
	{
		intProperty = v;
	}

	void TextureProxyBase::setFloatProperty(float value)
	{
		floatProperty = value;
	}

	namespace RenderBase
	{
		// Creates a material for the current render mode.
		MaterialBase* createMaterial()
		{
			if (renderMode == 0)
				return new RenderNew::Material();
			else if (renderMode == 1)
				return new Render::Material();
			else
				throw std::exception("Invalid factory type");
		}

		// Creates a render scene for the current render mode.
		// INFERRED: name; no caller is left in the shipped client (00551820).
		RenderSceneBase* createRenderScene()
		{
			if (renderMode == 0)
				return new RenderNew::RenderScene();
			else if (renderMode == 1)
				return new Render::RenderScene();
			else
				throw std::exception("Invalid factory type");
		}
	}
}

// Creates a part texture proxy for the current render mode.
RBX::TextureProxyBase* createPartTexture(G3D::TextureManager* textureManager, const std::string& filename, bool tiled)
{
	if (RBX::renderMode == 0)
		return new RBX::RenderNew::TextureProxy(*textureManager, filename, tiled);
	else if (RBX::renderMode == 1)
		return new RBX::Render::TextureProxy(*textureManager, filename, tiled);
	else
		throw std::exception("Invalid factory type");
}

// Creates a strip mega-texture proxy for the current render mode.
RBX::TextureProxyBase* createStripTexture(G3D::TextureManager* textureManager, const std::string& filename)
{
	if (RBX::renderMode == 0)
		return new RBX::RenderNew::MegaTextureProxy(*textureManager, filename);
	else if (RBX::renderMode == 1)
		return new RBX::Render::MegaTextureProxy(*textureManager, filename);
	else
		throw std::exception("Invalid factory type");
}

template G3D::VAR::VAR(const G3D::Array<G3D::Vector2>&, G3D::VARAreaRef);
