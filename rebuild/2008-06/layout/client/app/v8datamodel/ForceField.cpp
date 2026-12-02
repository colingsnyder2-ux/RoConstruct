// =============================================================================
// ForceField.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ForceField.cpp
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

// 2008-06 native RBX::ForceField (inactive); evidence in native-headers/v8datamodel/ForceField.h.
// Verified by tests/record_native_debris_forcefield.py (built with /fp:fast: renderPart 0062d200 reuses the 0.0f of
// the transparency compare as the green channel).
// askSetParent 0062d090 and the ancestor walk 0062d380 dynamic_cast to the native RBX::Workspace; render3dAdorn
// 0062d570 uses the native Instance::visitDescendents (0062d400). renderPart 0062d200 reads the part-embedded
// PartInstance alphaModifier (+0x328).
#include "v8datamodel/ForceField.h"
#include "v8datamodel/PartInstance.h"
#include "AppDraw/Draw.h"
#include <boost/bind.hpp>
#include "v8datamodel/Workspace.h"

namespace RBX
{
	char sForceField[] = "ForceField"; // 0095c3a8 (.data; doDeclare 005bf9c0, classDescriptor 005c0400)

	// Template members the shared headers only declare (same definitions as Explosion.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// 005c0400: the Described<ForceField, sForceField, FactoryProduct<...> >::classDescriptor row called by the
	// 005c3ca0 class-registration constructor (same static-local ClassDescriptor(parent, name) shape as the other
	// rows in the class-registration block).  sForceField is the 2008 char[] (.data at 0095c3a8), not a QBDB array.
	template<> Reflection::ClassDescriptor& Reflection::Described<ForceField, sForceField,
		FactoryProduct<ForceField, Instance, sForceField> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sForceField);
		return descriptor;
	}
}

using namespace RBX;

// 0062d200: bound with the adorn and cycle by render3dAdorn and applied to the parent and each descendant.
static void renderPart(boost::shared_ptr<Instance> instance, Adorn* adorn, int cycle)
{
	if (PartInstance* part = dynamic_cast<PartInstance*>(instance.get()))
	{
		// 0062d241: fld [part+0x328], the part-embedded PartInstance alphaModifier (the native-flags line now selects
		// /I{headers}/part-embedded, as Explosion's unit does); the original draws when it is non-zero.
		if (part->getAlphaModifier() != 0.0f)
		{
			float a = (cycle < 15 ? cycle : 30 - cycle) * (1.0f / 15.0f);
			Draw::selectionBox(part->getPart(), adorn, G3D::Color4(a, 0.0f, 1.0f - a, 0.5f)); // 00676e00 (Draw.cpp, Color4 overload)
		}
	}
}

namespace RBX
{
	// 0062d310: first half of its function-list row (0x70 bytes).
	bool ForceField::hasForceField(Instance* instance)
	{
		for (size_t i = 0; i < instance->numChildren(); ++i)
		{
			if (dynamic_cast<ForceField*>(instance->getChild(i)))
				return true;
		}

		return false;
	}

	// 0062d380: second half of the 0062d310 row; the tail recursion is a loop in the original.
	bool ForceField::isProtectedRecursive(Instance* instance)
	{
		if (hasForceField(instance))
			return true;

		Instance* parent = instance->getParent();
		if (parent && !dynamic_cast<Workspace*>(parent))
			return isProtectedRecursive(parent);

		return false;
	}

	ForceField::ForceField()
		: rendered(false),
		  sparkleCycle(0)
	{
		setName("ForceField");
	}

	bool ForceField::isProtected(Instance* instance)
	{
		return isProtectedRecursive(instance);
	}

	bool ForceField::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Workspace*>(instance) == NULL;
	}

	void ForceField::render3dAdorn(Adorn* adorn)
	{
		Instance* parent = getParent();

		if (rendered && !dynamic_cast<Workspace*>(parent))
		{
			sparkleCycle = (sparkleCycle + 1) % 30;
			parent->visitDescendents(boost::bind(&renderPart, _1, adorn, sparkleCycle));
			renderPart(shared_from(parent), adorn, sparkleCycle);
		}

		rendered = true;
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_bi::value<RBX::Adorn *>;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sForceField>();

// 2008-06 native ServiceProvider / Creatable / FactoryProduct template instances in the CRobloxWnd unit (application
// range 00454000..00460000, inactive). Verified by tests/record_native_app_unit454_2008.py. All headers are read-only.
//
// The rows lie in the COMDAT run of the CRobloxWnd unit (vtable 008199f4; its setDataModel 0045f7b0 calls
// create<ControllerService>):
//   * Name::doDeclare<sCamera>() 0045b240 (101 B, "Camera") and callDoDeclare<sCamera>() 0045b6f0 (5 B, a tail jump);
//     the static initializers 007ef9f0 / 007faf40 call doDeclare;
//   * ServiceProvider::doGetClassIndex<ControllerService>() 0045b2b0 (91 B, newIndex 00572690) and
//     callDoGetClassIndex<ControllerService>() 0045b820 (5 B);
//   * ServiceProvider::find<ControllerService>() const 0045dce0 (320 B) and create<ControllerService>() const 0045de20
//     (228 B), the same bodies as the Stats::StatsService rows of AppUnit454_2008ReportStats.cpp;
//   * Creatable<Instance>::create<C>() (120 B) and shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B) for
//     ControllerService 0045c580 / 0045c1a0 (malloc 0x144, ControllerService() 005cb9e0) and Camera 0045db40 /
//     0045da90 (Camera() 005cd9a0);
//   * FactoryProduct<C, Instance, sC>::Creator::create() const (175 B, slot 0 of the one-slot Creator vtable) for
//     ControllerService 0045d950 (vtable 00819d8c) and Camera 0045dbc0 (vtable 00819d94);
//   * Instance::for_eachChild<void (*)(Instance*)>(void (*)(Instance*)) const 0045c470 (260 B; inline member template
//     of v8tree/Instance.h, first emitted here: callers 0045c600 / 0045e3f0 in this unit, 0048c3e0 / 004add50 later).
// v8tree/Service.h and util/Object.h declare these templates without bodies; the definitions below are the ones
// AppUnit48C_2008Services.cpp and AppUnit400_2008Creators.cpp use.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Camera.h"
#include "util/Object.h"
#include "v8datamodel/PartInstance.h"     // setRenderImportance 0059dd50 (defined in PartInstanceProperties.cpp)
#include "v8datamodel/ModelInstance.h"

namespace RBX
{

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template ControllerService* ServiceProvider::find<ControllerService>() const;
	template ControllerService* ServiceProvider::create<ControllerService>() const;

	template const Name& Name::declare<sCamera>();
	template boost::shared_ptr<Object> FactoryProduct<ControllerService, Instance, sControllerService>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<Camera, Instance, sCamera>::Creator::create() const;

	template void Instance::for_eachChild<void (*)(Instance*)>(void (*)(Instance*)) const;

	// 0045c600 (88 B, registry placeholder func_0045c600; INFERRED name: the original is a file-local helper, its name is
	// not in the binary). Passed to for_eachChild 0045c470 by the CRobloxWnd frame body 0045e3f0 (local character from
	// Network::Players::findLocalCharacter 0049aca0) and by Humanoid::render3dAdorn 005d9c30 (identical-code folded or
	// shared): dynamic_cast<PartInstance*> (TypeDescriptor 0092dd50) -> setRenderImportance(1.0f) 0059dd50, otherwise
	// dynamic_cast<ModelInstance*> (TypeDescriptor 00932a40) and recursion through for_eachChild. Generalizes the donor
	// Humanoid::onLocalHumanoidEnteringWorkspace per-limb setRenderImportance(1.0f) calls to every part of the character.
	void setCharacterRenderImportance(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setRenderImportance(1.0f);
		else if (ModelInstance* model = dynamic_cast<ModelInstance*>(instance))
			model->for_eachChild(&setCharacterRenderImportance);
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::Camera>;
template class boost::shared_ptr<RBX::ControllerService>;

// INFERRED: sub_005c1810 (placeholder name for 005c1810 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/GeometryService.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c1810()
{
	return Creatable<Instance>::create<GeometryService>();
}

}

// 0045d950 ?create@Creator@?$FactoryProduct@VControllerService@RBX@@VInstance@2@$1?sControllerService@2@3PADA@RBX@@UBE?AV?$shared_p: explicit template instantiation (template_instances.py, byte-proved standalone)

