// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ForceField.h"
#include "v8datamodel/PartInstance.h"
#include "AppDraw/Draw.h"
#include <boost/bind.hpp>
#include "v8datamodel/Workspace.h"
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Camera.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	char sForceField[] = "ForceField"; // 0095c3a8 (.data; doDeclare 005bf9c0, classDescriptor 005c0400)

	// Template members the shared headers only declare (same definitions as Explosion.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	// 005c0400: the Described<ForceField, sForceField, FactoryProduct<...> >::classDescriptor row called by the
	// 005c3ca0 class-registration constructor (same static-local ClassDescriptor(parent, name) shape as the other
	// rows in the class-registration block).  sForceField is the 2008 char[] (.data at 0095c3a8), not a QBDB array.
	template<>
	Reflection::ClassDescriptor& Reflection::Described<ForceField, sForceField,
	    FactoryProduct<ForceField, Instance, sForceField> >::classDescriptor()
	{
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
		if (part->getAlphaModifier() != 0.0f)
		{
			float a = (cycle < 15 ? cycle : 30 - cycle) * (1.0f / 15.0f);
			Draw::selectionBox(
			    part->getPart(), adorn, G3D::Color4(a, 0.0f, 1.0f - a, 0.5f)); // 00676e00 (Draw.cpp, Color4 overload)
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

	ForceField::ForceField() : rendered(false), sparkleCycle(0)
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

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::find() const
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

	template<class Class>
	Class* ServiceProvider::create() const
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
	template boost::shared_ptr<Object> FactoryProduct<ControllerService, Instance,
	    sControllerService>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<Camera, Instance, sCamera>::Creator::create() const;

	template void Instance::for_eachChild<void (*)(Instance*)>(void (*)(Instance*)) const;

	// 0045c600 (88 B; INFERRED name: the original is a file-local helper, its name is
	// not in the binary). Passed to for_eachChild 0045c470 by the CRobloxWnd frame body 0045e3f0 (local character from
	// Network::Players::findLocalCharacter 0049aca0) and by Humanoid::render3dAdorn 005d9c30 (identical-code folded or
	// shared): dynamic_cast<PartInstance*> (TypeDescriptor 0092dd50) -> setRenderImportance(1.0f) 0059dd50, otherwise
	// Humanoid::onLocalHumanoidEnteringWorkspace per-limb setRenderImportance(1.0f) calls to every part of the character.
	void setCharacterRenderImportance(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setRenderImportance(1.0f);
		else if (ModelInstance* model = dynamic_cast<ModelInstance*>(instance))
			model->for_eachChild(&setCharacterRenderImportance);
	}
}

// 0045d950 ?create@Creator@?$FactoryProduct@VControllerService@RBX@@VInstance@2@$1?sControllerService@2@3PADA@RBX@@UBE?AV?$shared_p: explicit template instantiation

// 0045c580 ??$create@VControllerService@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VControllerService@RBX@@@boost@@XZ: explicit template instantiation

template class boost::_bi::value<RBX::Adorn*>;
template void RBX::Name::callDoDeclare<RBX::sForceField>();
template class boost::shared_ptr<RBX::Camera>;
template class boost::shared_ptr<RBX::ControllerService>;
template boost::shared_ptr<RBX::ControllerService> RBX::Creatable<RBX::Instance>::create<RBX::ControllerService>();
