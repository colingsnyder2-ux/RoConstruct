// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// RBX::Humanoid::getPrimitives 005d9db0 (thiscall, one vector reference, ret 4). STOPGAP, NOT BYTE-EXACT (never census).
// Exe: this null test, dynamic_cast<ModelInstance*>(parent +0x104), then the child visitor template instance 005d8540
// (children +0x108, checked iterators, fn + one argument) with the static callback 005d9d10, which dynamic_casts each child
// to PartInstance and push_back()s its embedded Primitive (+0x228). Written here as a plain functor over visitChildren;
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
