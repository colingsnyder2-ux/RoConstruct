// Material.h
// Declares MaterialBase, Level, Material.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
#include <G3D/Array.h>
#include <G3D/Color3.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/Texture.h>
#include "RbxGraphics/TextureProxyBase.h"
#include <OgreMaterial.h>

struct NativeRenderMaterialLayout;

namespace RBX
{
	namespace RenderNew
	{
		class RenderScene;   // RenderLib/RenderSceneNew2008.h
	}
}

namespace RBX
{
	namespace RenderBase
	{
		class __declspec(novtable) MaterialBase : public G3D::ReferenceCountedObject
		{
		public:
			class Level
			{
			public:
				Level()
				{
				}
				virtual bool isEmptyLevel() const                                            // slot 0
				{
					throw "shouldn't be here";
				}
				virtual ~Level()                                                             // slot 1
				{
				}
				virtual TextureProxyBaseRef baseTexture() const                              // slot 3
				{
					throw "shouldn't be here";
				}
				virtual G3D::ReferenceCountedPointer<G3D::Texture> baseTexture(G3D::RenderDevice* rd) const   // slot 2
				{
					throw "shouldn't be here";
				}
				virtual void setBaseTexture(TextureProxyBaseRef texture)                     // slot 4
				{
					throw "shouldn't be here";
				}
				virtual G3D::ReferenceCountedPointer<G3D::Texture> matte(G3D::RenderDevice* rd) const         // slot 5
				{
					throw "shouldn't be here";
				}
				virtual const G3D::Color3& color() const                                     // slot 6
				{
					throw "shouldn't be here";
				}
				virtual float specular() const                                               // slot 7
				{
					throw "shouldn't be here";
				}
				virtual float shiny() const                                                  // slot 8
				{
					throw "shouldn't be here";
				}
				virtual float reflect() const                                                // slot 9
				{
					throw "shouldn't be here";
				}
				virtual float transparent() const                                            // slot 10
				{
					throw "shouldn't be here";
				}
				virtual void configureRenderDevice(G3D::RenderDevice* rd) const             // slot 11
				{
					throw "shouldn't be here";
				}
			};

		public:
			virtual ~MaterialBase()
			{
			}
			virtual const Level& appendEmptyLevel() = 0;                                     // slot 1
			virtual const Level& appendLevel(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular,
			                                 float shiny, float reflect, float transparent) = 0;   // slot 3
			virtual const Level& appendLevel(G3D::Color3 color, float specular, float shiny, float reflect,
			                                 float transparent) = 0;                         // slot 2
			virtual size_t levelCount() const = 0;                                           // slot 4
			virtual Level& getLevel(int index) = 0;                                          // slot 5
			virtual const Level* detailLevel(float lvl) const = 0;                           // slot 6
			virtual bool veryTransparent() const = 0;                                        // slot 7
		};
	}

	namespace Render
	{
		class Material : public RenderBase::MaterialBase
		{
			friend struct ::NativeRenderMaterialLayout;

		public:
			class Level : public RenderBase::MaterialBase::Level
			{
				friend class Material;
				friend struct ::NativeRenderMaterialLayout;

			private:
				bool emptyLevel;                                                         // +0x04
				TextureProxyBaseRef mMatte;                                              // +0x08
				TextureProxyBaseRef mBaseTexture;                                        // +0x0c
				G3D::Color3 mColor;                                                      // +0x10
				float mSpecular;                                                         // +0x1c
				float mShiny;                                                            // +0x20
				float mReflect;                                                          // +0x24
				float mTransparent;                                                      // +0x28 (size 0x2c)

			public:
				Level();                                                                 // 007b7840
				Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny, float reflect,
				      float transparent);                                                // 007b78b0
				~Level();                                                                // 007b7a60

				virtual bool isEmptyLevel() const;
				virtual TextureProxyBaseRef baseTexture() const;
				virtual G3D::ReferenceCountedPointer<G3D::Texture> baseTexture(G3D::RenderDevice* rd) const;
				virtual void setBaseTexture(TextureProxyBaseRef texture);
				virtual G3D::ReferenceCountedPointer<G3D::Texture> matte(G3D::RenderDevice* rd) const;
				virtual const G3D::Color3& color() const;
				virtual float specular() const;
				virtual float shiny() const;
				virtual float reflect() const;
				virtual float transparent() const;
				virtual void configureRenderDevice(G3D::RenderDevice* rd) const;        // 007b7b10
			};

		private:
			G3D::Array<Level> levels;                                                    // +0x0c (size 0x18)

		public:
			Material();                                                                  // 007b80a0
			virtual ~Material();
			virtual const RenderBase::MaterialBase::Level& appendEmptyLevel();
			virtual const RenderBase::MaterialBase::Level& appendLevel(TextureProxyBaseRef baseTexture,
				G3D::Color3 color, float specular, float shiny, float reflect, float transparent);
			virtual const RenderBase::MaterialBase::Level& appendLevel(G3D::Color3 color, float specular, float shiny,
				float reflect, float transparent);
			virtual size_t levelCount() const;
			virtual RenderBase::MaterialBase::Level& getLevel(int index);
			virtual const RenderBase::MaterialBase::Level* detailLevel(float lvl) const;
			virtual bool veryTransparent() const;
		};
	}

	namespace RenderNew
	{
		class Material : public RenderBase::MaterialBase
		{
			friend struct ::NativeRenderMaterialLayout;

		public:
			class Level : public RenderBase::MaterialBase::Level
			{
				friend class Material;
				friend struct ::NativeRenderMaterialLayout;
				// RenderScene::render 007ab0a0 reads and assigns ogreMaterial (+0x2c, MaterialPtr pRep +0x30 at 007abbad /
				// 007abc3c / 007abe45 / 007ac483 / 007ac9ab) after dynamic_cast of getLevel(i) to this class (RTTI 0096be2c).
				friend class RenderScene;

			private:
				bool emptyLevel;                                                         // +0x04
				TextureProxyBaseRef mMatte;                                              // +0x08
				TextureProxyBaseRef mBaseTexture;                                        // +0x0c
				G3D::Color3 mColor;                                                      // +0x10
				float mSpecular;                                                         // +0x1c
				float mShiny;                                                            // +0x20
				float mReflect;                                                          // +0x24
				float mTransparent;                                                      // +0x28
				Ogre::MaterialPtr ogreMaterial;                                          // +0x2c (size 0x38)
			public:
				Ogre::MaterialPtr& getOgreMaterial() { return ogreMaterial; }            // INFERRED: name (render 007ab0a0)
			private:

			public:
				Level();                                                                 // 007ad1a0
				Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny, float reflect,
				      float transparent);                                                // 007ad230
				~Level();                                                                // 007ad310

				virtual bool isEmptyLevel() const;
				virtual TextureProxyBaseRef baseTexture() const;
				virtual G3D::ReferenceCountedPointer<G3D::Texture> baseTexture(G3D::RenderDevice* rd) const;
				virtual void setBaseTexture(TextureProxyBaseRef texture);
				virtual G3D::ReferenceCountedPointer<G3D::Texture> matte(G3D::RenderDevice* rd) const;
				virtual const G3D::Color3& color() const;
				virtual float specular() const;
				virtual float shiny() const;
				virtual float reflect() const;
				virtual float transparent() const;
			};

		private:
			G3D::Array<Level> levels;                                                    // +0x0c (size 0x18)

		public:
			Material();                                                                  // 007ad960
			virtual ~Material();
			virtual const RenderBase::MaterialBase::Level& appendEmptyLevel();
			virtual const RenderBase::MaterialBase::Level& appendLevel(TextureProxyBaseRef baseTexture,
				G3D::Color3 color, float specular, float shiny, float reflect, float transparent);
			virtual const RenderBase::MaterialBase::Level& appendLevel(G3D::Color3 color, float specular, float shiny,
				float reflect, float transparent);
			virtual size_t levelCount() const;
			virtual RenderBase::MaterialBase::Level& getLevel(int index);
			virtual const RenderBase::MaterialBase::Level* detailLevel(float lvl) const;
			virtual bool veryTransparent() const;
		};
	}
}
