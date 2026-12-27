// ForceField.cpp
// ForceField: protective sparkle effect drawn over its parent's parts.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ForceField.h"
#include "v8datamodel/PartInstance.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Workspace.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sForceField[] = "ForceField"; // 0095c3a8 (.data; doDeclare 005bf9c0, classDescriptor 005c0400)

	// 005c0400: ForceField class descriptor.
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
	// Returns true if the instance has a force field as a direct child.
	// 0062d310
	bool ForceField::hasForceField(Instance* instance)
	{
		for (size_t i = 0; i < instance->numChildren(); ++i)
		{
			if (dynamic_cast<ForceField*>(instance->getChild(i)))
				return true;
		}

		return false;
	}

	// 0062d380: the tail recursion is a loop in the original.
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

	// Draws the animated force field over every part of the parent model.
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

	// Sets full render importance on every part under the instance.
	// 0045c600 (INFERRED name).
	void setCharacterRenderImportance(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setRenderImportance(1.0f);
		else if (ModelInstance* model = dynamic_cast<ModelInstance*>(instance))
			model->for_eachChild(&setCharacterRenderImportance);
	}
}

// 0045d950

// 0045c580
