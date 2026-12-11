// =============================================================================
// ForceField__AppUnit454_2008WndServices.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ForceField__AppUnit454_2008WndServices.cpp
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

#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Camera.h"
#include "util/Object.h"
#include "v8datamodel/PartInstance.h"     // setRenderImportance 0059dd50 (defined in PartInstanceProperties.cpp)
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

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
	void setCharacterRenderImportance(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setRenderImportance(1.0f);
		else if (ModelInstance* model = dynamic_cast<ModelInstance*>(instance))
			model->for_eachChild(&setCharacterRenderImportance);
	}
}

template class boost::shared_ptr<RBX::Camera>;
template class boost::shared_ptr<RBX::ControllerService>;
