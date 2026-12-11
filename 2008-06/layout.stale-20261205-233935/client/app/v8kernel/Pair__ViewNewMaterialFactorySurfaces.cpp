// =============================================================================
// Pair__ViewNewMaterialFactorySurfaces.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Pair__ViewNewMaterialFactorySurfaces.cpp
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

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <windows.h>
#include <map>
#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include "v8datamodel/BrickColor.h"
namespace G3D { class TextureManager; }
#include "RbxGraphics/TextureProxyBase2008.h"
#include "RenderLib/Material2008.h"

// Unit-local declaration of RBX::ViewNew::MaterialFactory: the union of the two profile copies
// materialfactory-surfaces/ViewNew/MaterialFactory2008.h (layout, ctor, getSurfacesTexture) and
// partmaterial-profile/ViewNew/MaterialFactory2008.h (Attributes, getMegaMaterial, getMaterial), member for member
// as those headers declare them. Each copy lacks the other's members, so neither can be included here. Proposal:
// merge both into ViewNew/MaterialFactory2008.h and include it instead.
namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}

	namespace ViewNew
	{
		class MaterialFactory
		{
			// INFERRED: four reference-counted fields from destructor 004d7460; names follow donor.
			G3D::ReferenceCountedPointer<TextureProxyBase> megaTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> surfacesTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> fileMeshTexture;
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> fileMeshMaterial;
		public:
			// INFERRED: 12-byte material-cache key used by the 2008 comparator.
			struct Attributes
			{
				BrickColor color;
				float transparency;
				float reflectance;
				bool operator<(const Attributes& other) const;
			};
			// INFERRED: 004d9aa3 passes textureManager to constructor 004f0920.
			MaterialFactory(G3D::TextureManager*);
			~MaterialFactory();                                          // 004d7460
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMegaMaterial(Attributes attributes); // 004f1a60
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(Attributes attributes);     // 004f1c60
			// INFERRED: 004f0a20 (thiscall, hidden result, Color3 by value, ret 0x10); name and shape follow the donor
			G3D::ReferenceCountedPointer<TextureProxyBase> getSurfacesTexture(G3D::Color3 tint);
		};
	}
}

namespace RBX { namespace ViewNew {

static float specular = 0.9f;
static float shiny = 50.0f;

namespace {
// INFERRED: name. The 2007 donor keeps database / megaDatabase as MaterialFactory members; the 2008 lookups instead
typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> > Database;
struct Databases
{
	Database database;
	Database megaDatabase;
	boost::recursive_mutex mutex;
};
Databases* databases;                              // 00972880
boost::once_flag databasesFlag = BOOST_ONCE_INIT;  // 00972884

void initDatabases()
{
	databases = new Databases;
}

// Atomic weak->strong lock: prevents G3D WeakReferenceCountedPointer::createStrongPtr()
// from resurrecting a dying MaterialBase (refCount == 0) during Reset/render race.
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> tryLockWeak(
	G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase>& weak)
{
	RenderBase::MaterialBase* volatile* pSlot =
		reinterpret_cast<RenderBase::MaterialBase* volatile*>(reinterpret_cast<char*>(&weak) + 4);
	RenderBase::MaterialBase* raw = *pSlot;
	if (!raw) return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
	volatile long* rc = reinterpret_cast<volatile long*>(reinterpret_cast<char*>(raw) + 4);
	for (;;) {
		long c = *rc;
		if (c <= 0) {
			for (int i = 0; i < 4000 && *pSlot == raw; ++i) Sleep(0);
			return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
		}
		if (InterlockedCompareExchange(rc, c + 1, c) == c) {
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> out(raw);
			InterlockedDecrement(rc);
			return out;
		}
	}
}
}

// 004f0a20. INFERRED: a named null base reference (the donor passes a temporary); with the temporary the load of
G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
{
	TextureProxyBaseRef base;
	return surfacesTexture->shade(tint, base);
}

G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMegaMaterial(Attributes attributes)
{
	boost::call_once(initDatabases, databasesFlag);
	Databases* d = databases;
	boost::recursive_mutex::scoped_lock lock(d->mutex);

	Attributes filteredAttributes = {BrickColor::legoGray(), attributes.transparency, attributes.reflectance};

	G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
	Database::iterator iter = d->megaDatabase.find(filteredAttributes);
	if (iter != d->megaDatabase.end()) {
		result = tryLockWeak(iter->second);
	}

	if (result.isNull()) {
		result = RenderBase::createMaterial();
		// INFERRED: the 2008 body reads the filtered copy (004f1b98 / 004f1bc5 load +0x30 / +0x34, not the arguments).
		if (filteredAttributes.transparency == 1.0f) {
			result->appendEmptyLevel();
		}
		else {
			result->appendLevel(
				megaTexture,
				G3D::Color3::white(),
				specular,
				shiny,
				filteredAttributes.reflectance,
				filteredAttributes.transparency);
		}
		d->megaDatabase[filteredAttributes] = result;
	}

	return result;
}

G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMaterial(Attributes attributes)
{
	boost::call_once(initDatabases, databasesFlag);
	Databases* d = databases;
	boost::recursive_mutex::scoped_lock lock(d->mutex);

	G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
	Database::iterator iter = d->database.find(attributes);
	if (iter != d->database.end()) {
		result = tryLockWeak(iter->second);
	}

	if (result.isNull()) {
		G3D::Color3 color3 = attributes.color.color3();
		G3D::ReferenceCountedPointer<TextureProxyBase> texture = getSurfacesTexture(color3);

		result = RenderBase::createMaterial();
		if (attributes.transparency == 1.0f) {
			result->appendEmptyLevel();
		}
		else {
			result->appendLevel(texture, G3D::Color3::WHITE, specular, shiny, attributes.reflectance, attributes.transparency);
		}
		d->database[attributes] = result;
	}

	return result;
}
} }
