// TextureProxyBase.h
// Declares TextureProxyBase.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
#include <G3D/ReferenceCount.h>
#include <G3D/Vector2.h>
#include <G3D/Color3.h>

namespace G3D
{
	class Texture;
	class RenderDevice;
}

namespace RBX
{
	class TextureProxyBase;
	typedef G3D::ReferenceCountedPointer<TextureProxyBase> TextureProxyBaseRef;

	class TextureProxyBase : public G3D::ReferenceCountedObject
	{
	public:
		std::string filename;                                                     // +0x0c
		int intProperty;                                                          // +0x28 (ctor: 1)
		float floatProperty;                                                      // +0x2c (ctor: 1.0f)

	public:
		TextureProxyBase();                                                       // 00551bf0
		virtual ~TextureProxyBase()                                               // slot 0: 00551cf0 / ??_G 00551d50
		{
		}
		virtual void setIntProperty(int value);                                   // slot 1: 00551c70
		virtual int getIntProperty() const;                                       // slot 2: 00551c90
		virtual void setFloatProperty(float value);                               // slot 3: 00551cb0
		virtual float getFloatProperty() const;                                   // slot 4: 00551cd0
		virtual G3D::Vector2 getSize() = 0;                                       // slot 5
		virtual G3D::ReferenceCountedPointer<G3D::Texture> resolve(G3D::RenderDevice* rd) = 0;              // slot 6
		virtual TextureProxyBaseRef shade(const G3D::Color3& color, const TextureProxyBaseRef& base) = 0;   // slot 7
	};
}
