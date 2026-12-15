// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /I{headers}/materialfactory-surfaces /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 native RBX::ViewNew::MaterialFactory lookups (inactive), rows of the original MaterialFactory unit
// (ctor 004f0920 .. getMaterial 004f1c60): getSurfacesTexture 004f0a20, the material-cache singleton (ctor 004f1990,
// call_once initializer 004f1a00, pointer 00972880, once flag 00972884), getMegaMaterial 004f1a60, getMaterial 004f1c60.
// getSurfacesTexture identity: its only caller getMaterial 004f1c60 passes the BrickColor::color3 005b6270 result by
// value (three fstp into `sub esp, 0xc`) with a hidden result and this = the factory; the body loads +0x4
// (surfacesTexture, filled by the ctor from createPartTexture "textures\surfaces.png") and calls TextureProxyBase slot 7
// shade(color, TextureProxyBaseRef()) into the result, then releases the null temporary.
// Donor: tools/openrbx Client/RbxView/MaterialFactory.cpp getSurfacesTexture / getMegaMaterial / getMaterial.
// Flags from ViewRbxGfxConstructor2008.cpp (the MaterialFactory ctor 004f0920 unit); /D_AFXDLL because the runner
// force-includes afx.h for /EH sources (the client is an MFC-DLL application, mfcs90.lib).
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
		// 00551730 (AppUnit550AggregateChunk.cpp; declared in RenderLib/AggregateChunk2008.h).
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
			// tools/openrbx Client/RbxView/MaterialFactory.cpp getSurfacesTexture: surfacesTexture (+0x4) shade (slot 7).
			G3D::ReferenceCountedPointer<TextureProxyBase> getSurfacesTexture(G3D::Color3 tint);
		};
	}
}

namespace RBX { namespace ViewNew {

// 00941d5c / 00941d60: writable .data floats loaded by both lookups (donor `static float specular = 0.9f, shiny = 50.0f`).
static float specular = 0.9f;
static float shiny = 50.0f;

namespace {
// INFERRED: name. The 2007 donor keeps database / megaDatabase as MaterialFactory members; the 2008 lookups instead
// share one heap object (operator new 0x4c in 004f1a00): two map<Attributes, WeakReferenceCountedPointer<MaterialBase>>
// at +0x0 / +0x20 (map ctor 004f0fc0 twice in 004f1990; getMaterial searches +0x0, getMegaMaterial +0x20) and a
// boost::recursive_mutex at +0x40 (ctor 00563070, do_lock 00563090 / do_unlock 005630e0 through an inlined scoped_lock).
typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> > Database;
struct Databases
{
	Database database;
	Database megaDatabase;
	boost::recursive_mutex mutex;
};
Databases* databases;                              // 00972880
boost::once_flag databasesFlag = BOOST_ONCE_INIT;  // 00972884

// 004f1a00 (boost::call_once target; new 0x4c, ctor 004f1990, stores 00972880).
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
// +0x4 is scheduled before the EH-state store, the named local gives the original order.
G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
{
	TextureProxyBaseRef base;
	return surfacesTexture->shade(tint, base);
}

// 004f1a60 (thiscall, hidden result, Attributes by value, ret 0x10; callers Part::getMaterial 004eb190).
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
			result->appendLevel(megaTexture, G3D::Color3::white(), specular, shiny, filteredAttributes.reflectance, filteredAttributes.transparency);
		}
		d->megaDatabase[filteredAttributes] = result;
	}

	return result;
}

// 004f1c60 (thiscall, hidden result, Attributes by value, ret 0x10; callers Part::getMaterial 004eb190).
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
