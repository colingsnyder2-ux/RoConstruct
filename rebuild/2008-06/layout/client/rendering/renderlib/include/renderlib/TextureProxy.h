// TextureProxy.h
// Declares TextureProxy, MegaTextureProxy, BadConversion.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Color3uint8.h>
#include <string>
#include <stdexcept>
#include <G3D/Color3.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/Texture.h>
#include <GLG3D/TextureManager.h>
#include "RbxGraphics/TextureProxyBase.h"
#include <OgreTexture.h>

namespace RBX
{
	namespace RenderNew
	{
		class RenderScene;   // RenderLib/RenderSceneNew2008.h
	}

	namespace Render
	{
		class TextureProxy : public TextureProxyBase
		{

		protected:
			G3D::ReferenceCountedPointer<G3D::Texture> texture;                  // +0x30
			bool loaded;                                                          // +0x34
			G3D::TextureManager* textureManager;                                  // +0x38
			bool tiled;                                                           // +0x3c
			G3D::ReferenceCountedPointer<TextureProxy> root;                      // +0x40
			G3D::ReferenceCountedPointer<TextureProxy> shadeTexture;              // +0x44
			G3D::Color3 shadeColor;                                               // +0x48 (size 0x54)

		public:
			static void shadePixel(const G3D::Color3uint8&, G3D::Color3uint8&);
			TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled);   // 00551b30
		protected:
			TextureProxy(G3D::ReferenceCountedPointer<TextureProxy> root);                               // 007b8450
		public:
			G3D::ReferenceCountedPointer<TextureProxy> alphaOnlyVersion();                               // 007b8eb0
			virtual G3D::Vector2 getSize();                                                               // slot 5 007b8f40
			virtual G3D::ReferenceCountedPointer<G3D::Texture> resolve(G3D::RenderDevice* rd);           // slot 6 007b8610
			virtual TextureProxyBaseRef shade(const G3D::Color3& color, const TextureProxyBaseRef& base); // slot 7 007b8500
			virtual G3D::ReferenceCountedPointer<G3D::Texture> getIfResolved() const;                    // slot 8 007b85e0
		};

		class MegaTextureProxy : public TextureProxy
		{

		protected:
			float scalar;                                                         // +0x54 (ctor: 0; size 0x58; name is a choice)

		public:
			static const size_t numStrips = 32;                                   // resolve 007b9000: std::min against the const 0080b350
			MegaTextureProxy(G3D::TextureManager& textureManager, const std::string& filename);          // 007b8fb0
			virtual G3D::ReferenceCountedPointer<G3D::Texture> resolve(G3D::RenderDevice* rd);           // slot 6 007b9000
			virtual TextureProxyBaseRef shade(const G3D::Color3& color, const TextureProxyBaseRef& base) // slot 7 007b8fe0
			{
				return NULL;
			}
		};
	}

	namespace RenderNew
	{
		class BadConversion : public std::runtime_error
		{
		public:
			BadConversion(const std::string& s)
				: std::runtime_error(s)
			{
			}
		};

		std::string stringify(double x);                                          // 007adbe0

		class TextureProxy : public TextureProxyBase
		{
			// RenderScene::render 007ab0a0 copies ogreTexture (+0x54: dynamic_cast to RTTI 00942f14, add eax 0x54,
			// TexturePtr copy ctor at 007ac040).
			friend class RenderScene;

		protected:
			G3D::ReferenceCountedPointer<G3D::Texture> texture;                  // +0x30
			bool loaded;                                                          // +0x34
			G3D::TextureManager* textureManager;                                  // +0x38
			bool tiled;                                                           // +0x3c
			G3D::ReferenceCountedPointer<TextureProxy> root;                      // +0x40
			G3D::ReferenceCountedPointer<TextureProxy> shadeTexture;              // +0x44
			G3D::Color3 shadeColor;                                               // +0x48
			Ogre::TexturePtr ogreTexture;                                         // +0x54 (size 0x60)

		public:
			// INFERRED: helper declaration from exact resolve analog.
			static void shadePixel(const G3D::Color3uint8&, G3D::Color3uint8&);
			TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled);   // 00551e30
			TextureProxy(const std::string& name);                                                       // 0066ffb0
		protected:
			TextureProxy(G3D::ReferenceCountedPointer<TextureProxy> root);                               // 007ade10
		public:
			~TextureProxy();                                                                              // 007ae3b0
			virtual G3D::Vector2 getSize();                                                               // slot 5 007adb70
			virtual G3D::ReferenceCountedPointer<G3D::Texture> resolve(G3D::RenderDevice* rd);           // slot 6 007aec70
			virtual TextureProxyBaseRef shade(const G3D::Color3& color, const TextureProxyBaseRef& base); // slot 7 007aded0
		};

		class MegaTextureProxy : public TextureProxy
		{

		protected:
			float scalar;                                                         // +0x60 (ctor: 0; size 0x64; name is a choice)

		public:
			// INFERRED: 007ae4e0 uses a 32-strip atlas.
			static const size_t numStrips = 32;
			MegaTextureProxy(G3D::TextureManager& textureManager, const std::string& filename);          // 007ae4b0
			virtual G3D::ReferenceCountedPointer<G3D::Texture> resolve(G3D::RenderDevice* rd);           // slot 6 007ae4e0
			virtual TextureProxyBaseRef shade(const G3D::Color3& color, const TextureProxyBaseRef& base) // slot 7 007b8fe0
			{
				return NULL;
			}
		};
	}
}

namespace G3D { class TextureManager; }
namespace RBX { class TextureProxyBase; }
RBX::TextureProxyBase* createPartTexture(G3D::TextureManager* textureManager, const std::string& filename, bool tiled);
RBX::TextureProxyBase* createStripTexture(G3D::TextureManager* textureManager, const std::string& filename);
