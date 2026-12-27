// Sparkles.cpp
// Sparkles effect drawn at its parent part.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/PartInstance.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sSparkles[] = "Sparkles"; // 0096181c (classDescriptor 005c0780)

	Reflection::BoundProp<bool, 1> Sparkles::prop_Enabled(
	    "Enabled", "Data", &Sparkles::enabled, Reflection::PropertyDescriptor::STANDARD);

	Sparkles::Sparkles() : enabled(true)
	{
		setName("Sparkles");
	}

	Sparkles::~Sparkles() {}

	bool Sparkles::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != 0;
	}

	// Draws sparkles at the parent part's position when enabled.
	void Sparkles::render3dAdorn(Adorn* adorn)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());
		if (part && enabled)
		{
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(part->getCoordinateFrame().translation));
			adorn->sparkle();
		}
	}
}
