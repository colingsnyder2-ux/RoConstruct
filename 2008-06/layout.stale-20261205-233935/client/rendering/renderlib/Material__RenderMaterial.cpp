// =============================================================================
// Material__RenderMaterial.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Material__RenderMaterial.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/Material2008.h"
#include "RenderLib/TextureProxy2008.h"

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

		Material::Level::~Level()
		{
		}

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

		Material::Material()
		{
		}

		Material::~Material()
		{
		}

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

		const RenderBase::MaterialBase::Level& Material::appendLevel(G3D::Color3 color, float specular, float shiny,
			float reflect, float transparent)
		{
			levels.append(Level(NULL, color, specular, shiny, reflect, transparent));
			return levels.last();
		}
	}
}

template class G3D::ReferenceCountedPointer<RBX::Render::TextureProxy>;
