// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED from that asm, the visitor/callback pair is not reproduced as separate functions.
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include <vector>

namespace
{
	struct AddPrimitive
	{
		std::vector<RBX::Primitive*>* out;
		void operator()(boost::shared_ptr<RBX::Instance> child) const
		{
			if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(child.get()))
				out->push_back(part->getPrimitive());
		}
	};
}

namespace RBX
{
	void Humanoid::getPrimitives(std::vector<Primitive*>& primitives)
	{
		if (this)
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(getParent()))
			{
				AddPrimitive visitor = { &primitives };
				model->visitChildren(visitor);
			}
	}
}
