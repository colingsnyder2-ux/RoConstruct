// MaterialFactory.cpp
// Creates and caches render materials by color, transparency and reflectance.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include "viewrbx-ctor-profile/ViewNew/MaterialFactory2008.h"

namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}

	namespace ViewNew
	{
		MaterialFactory::~MaterialFactory() {}

		// Orders attributes by color, transparency, then reflectance for use as a map key.
		bool MaterialFactory::Attributes::operator<(const Attributes& other) const
		{
			if (color < other.color)
				return true;
			if (color > other.color)
				return false;
			if (transparency < other.transparency)
				return true;
			if (transparency > other.transparency)
				return false;
			return reflectance < other.reflectance;
		}

		static float specular = 0.9f;
		static float shiny = 50.0f;

		namespace
		{
			typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> >
			    Database;

			struct Databases
			{
				Database database;
				Database megaDatabase;
				boost::recursive_mutex mutex;
			};

			Databases* databases;                             // 00972880
			boost::once_flag databasesFlag = BOOST_ONCE_INIT; // 00972884

			void initDatabases()
			{
				databases = new Databases;
			}
		}

		G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
		{
			TextureProxyBaseRef base;
			return surfacesTexture->shade(tint, base);
		}

		// Returns the cached mega-texture material for these attributes, ignoring color.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMegaMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			Attributes filteredAttributes = {BrickColor::legoGray(), attributes.transparency, attributes.reflectance};

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->megaDatabase.find(filteredAttributes);
			if (iter != d->megaDatabase.end())
				result = iter->second.createStrongPtr();

			if (result.isNull())
			{
				result = RenderBase::createMaterial();
				// INFERRED: the 2008 body reads the filtered copy (004f1b98 / 004f1bc5 load +0x30 / +0x34, not the arguments).
				if (filteredAttributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(megaTexture, G3D::Color3::white(), specular, shiny,
					    filteredAttributes.reflectance, filteredAttributes.transparency);
				}
				d->megaDatabase[filteredAttributes] = result;
			}

			return result;
		}

		// Returns the cached material for these attributes, creating it if needed.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->database.find(attributes);
			if (iter != d->database.end())
				result = iter->second.createStrongPtr();

			if (result.isNull())
			{
				G3D::Color3 color3 = attributes.color.color3();
				G3D::ReferenceCountedPointer<TextureProxyBase> texture = getSurfacesTexture(color3);

				result = RenderBase::createMaterial();
				if (attributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(
					    texture, G3D::Color3::WHITE, specular, shiny, attributes.reflectance, attributes.transparency);
				}
				d->database[attributes] = result;
			}

			return result;
		}
	}
}
