// Material.cpp
// Render materials made of detail levels with textures, color and shine.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/Material2008.h"
#include "RenderLib/TextureProxy2008.h"
#include <OgreMaterialManager.h>
#include <OgreLogManager.h>

namespace RBX
{
	namespace Render
	{
		size_t Material::levelCount() const
		{
			return levels.size();
		}

		RenderBase::MaterialBase::Level& Material::getLevel(int index)
		{
			return levels[index];
		}

		// Picks the detail level for a quality value between 0 and 1.
		const RenderBase::MaterialBase::Level* Material::detailLevel(float lvl) const
		{
			if (levelCount() == 0)
			{
				return NULL;
			}
			else
			{
				int sizeMinusOne = levels.size() - 1;
				int level = lvl * levels.size();

				if (level <= 0)
					level = 0;
				else if (level >= sizeMinusOne)
					level = sizeMinusOne;

				const Level& detail = levels[level];
				return detail.isEmptyLevel() ? NULL : &detail;
			}
		}

		bool Material::veryTransparent() const
		{
			return levels.size() > 0 && levels[0].mTransparent > 0.25f;
		}

		bool Material::Level::isEmptyLevel() const
		{
			return emptyLevel;
		}

		TextureProxyBaseRef Material::Level::baseTexture() const
		{
			return mBaseTexture;
		}

		const G3D::Color3& Material::Level::color() const
		{
			return mColor;
		}

		float Material::Level::specular() const
		{
			return mSpecular;
		}

		float Material::Level::shiny() const
		{
			return mShiny;
		}

		float Material::Level::reflect() const
		{
			return mReflect;
		}

		float Material::Level::transparent() const
		{
			return mTransparent;
		}

		// Returns the level's base texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::baseTexture(G3D::RenderDevice* rd) const
		{
			if (mBaseTexture.isNull())
				return NULL;
			else
				return mBaseTexture->resolve(rd);
		}

		void Material::Level::setBaseTexture(TextureProxyBaseRef texture)
		{
			mBaseTexture = texture;
		}

		// Returns the level's alpha matte texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::matte(G3D::RenderDevice* rd) const
		{
			if (mMatte.isNull())
				return NULL;
			else
				return mMatte->resolve(rd);
		}

		Material::Level::Level()
		    : emptyLevel(true),
		      mColor(G3D::Color3::white()),
		      mSpecular(0.0f),
		      mShiny(0.0f),
		      mReflect(0.0f),
		      mTransparent(0.0f)
		{
		}

		// Stores the surface values and derives a matte from the texture.
		Material::Level::Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny,
		    float reflect, float transparent)
		    : emptyLevel(false),
		      mBaseTexture(baseTexture),
		      mColor(color),
		      mSpecular(specular),
		      mShiny(shiny),
		      mReflect(reflect),
		      mTransparent(transparent)
		{
			if (baseTexture.notNull())
				mMatte = dynamic_cast<TextureProxy*>(baseTexture.getPointer())->alphaOnlyVersion();
			if (mTransparent > 0.0f)
				mReflect = 0.0f;
		}

		Material::Level::~Level() {}

		// Applies the level's color, shine and textures to the render device.
		void Material::Level::configureRenderDevice(G3D::RenderDevice* rd) const
		{
			rd->setColor(color());
			rd->setSpecularCoefficient(specular());
			rd->setShininess(shiny());
			rd->setTexture(0, baseTexture(rd));
			if (mBaseTexture.notNull())
			{
				switch (mBaseTexture->getIntProperty())
				{
				case 0:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_INTERPOLATE);
					break;
				case 1:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_MODULATE);
					break;
				case 2:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_REPLACE);
					break;
				default:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_MODULATE);
					break;
				}
			}
		}

		Material::Material() {}

		Material::~Material() {}

		const RenderBase::MaterialBase::Level& Material::appendEmptyLevel()
		{
			return levels.next();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(TextureProxyBaseRef baseTexture, G3D::Color3 color,
		    float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(baseTexture, color, specular, shiny, reflect, transparent));
			return levels.last();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(
		    G3D::Color3 color, float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(NULL, color, specular, shiny, reflect, transparent));
			return levels.last();
		}
	}
}

// Rounds up to a power of two, at least 2.
int __fastcall roundUpToPowerOfTwo(int value)
{
	if (value < 2)
		return 2;
	int result = 1;
	if (value > result)
	{
		do
			result += result;
		while (result < value);
	}
	return result;
}

namespace RBX
{
	namespace RenderNew
	{
		size_t Material::levelCount() const
		{
			return levels.size();
		}

		RenderBase::MaterialBase::Level& Material::getLevel(int index)
		{
			return levels[index];
		}

		// Picks the detail level for a quality value between 0 and 1.
		const RenderBase::MaterialBase::Level* Material::detailLevel(float lvl) const
		{
			if (levelCount() == 0)
			{
				return NULL;
			}
			else
			{
				int sizeMinusOne = levels.size() - 1;
				int level = lvl * levels.size();

				if (level <= 0)
					level = 0;
				else if (level >= sizeMinusOne)
					level = sizeMinusOne;

				const Level& detail = levels[level];
				return detail.isEmptyLevel() ? NULL : &detail;
			}
		}

		bool Material::veryTransparent() const
		{
			return levels.size() > 0 && levels[0].mTransparent > 0.25f;
		}

		bool Material::Level::isEmptyLevel() const
		{
			return emptyLevel;
		}

		TextureProxyBaseRef Material::Level::baseTexture() const
		{
			return mBaseTexture;
		}

		const G3D::Color3& Material::Level::color() const
		{
			return mColor;
		}

		float Material::Level::specular() const
		{
			return mSpecular;
		}

		float Material::Level::shiny() const
		{
			return mShiny;
		}

		float Material::Level::reflect() const
		{
			return mReflect;
		}

		float Material::Level::transparent() const
		{
			return mTransparent;
		}

		// Returns the level's base texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::baseTexture(G3D::RenderDevice* rd) const
		{
			if (mBaseTexture.isNull())
				return NULL;
			else
				return mBaseTexture->resolve(rd);
		}

		void Material::Level::setBaseTexture(TextureProxyBaseRef texture)
		{
			mBaseTexture = texture;
		}

		// Returns the level's alpha matte texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::matte(G3D::RenderDevice* rd) const
		{
			if (mMatte.isNull())
				return NULL;
			else
				return mMatte->resolve(rd);
		}

		Material::Level::Level()
		    : emptyLevel(true),
		      mColor(G3D::Color3::white()),
		      mSpecular(0.0f),
		      mShiny(0.0f),
		      mReflect(0.0f),
		      mTransparent(0.0f),
		      ogreMaterial(NULL)
		{
		}

		Material::Level::Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny,
		    float reflect, float transparent)
		    : emptyLevel(false),
		      mBaseTexture(baseTexture),
		      mColor(color),
		      mSpecular(specular),
		      mShiny(shiny),
		      mReflect(reflect),
		      mTransparent(transparent),
		      ogreMaterial(NULL)
		{
		}

		// Removes the Ogre material created for this level.
		Material::Level::~Level()
		{
			if (!ogreMaterial.isNull())
			{
				std::string name = ogreMaterial->getName();
				Ogre::MaterialManager::getSingleton().remove(ogreMaterial->getHandle());
				Ogre::LogManager::getSingleton().logMessage("RBX removed " + name);
			}
		}

		Material::Material() {}

		Material::~Material() {}

		const RenderBase::MaterialBase::Level& Material::appendEmptyLevel()
		{
			return levels.next();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(TextureProxyBaseRef baseTexture, G3D::Color3 color,
		    float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(baseTexture, color, specular, shiny, reflect, transparent));
			return levels.last();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(
		    G3D::Color3 color, float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(NULL, color, specular, shiny, reflect, transparent));
			return levels.last();
		}
	}
}
