// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/TextureProxy2008.h"
#include "RenderLib/Material2008.h" // completes RenderBase::MaterialBase (needs the Ogre 1.4.5 client headers)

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
}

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

template void G3D::RenderDevice::sendIndices<unsigned short>(
    G3D::RenderDevice::Primitive, const G3D::Array<unsigned short>&);

namespace RBX
{
	extern int renderMode;
} // 00942ec4

namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial()
		{
			if (renderMode == 0)
				return new RenderNew::Material();
			else if (renderMode == 1)
				return new Render::Material();
			else
				throw std::exception("Invalid factory type");
		}
	}
}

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
