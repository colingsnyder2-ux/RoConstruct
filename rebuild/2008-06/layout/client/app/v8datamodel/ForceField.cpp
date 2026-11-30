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
#include "v8datamodel/UserController.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ControllerService, RBX::Instance, RBX::sControllerService>::Creator::create() const;
