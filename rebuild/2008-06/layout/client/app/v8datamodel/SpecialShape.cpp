// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/custommesh.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	const float SpecialShape::getAlpha() const
	{
		Instance* parent = getParent();
		if (!parent)
			return 0.0f;

		if (PartInstance* part = dynamic_cast<PartInstance*>(parent))
			return part->alpha();

		return 0.0f;
	}
}
