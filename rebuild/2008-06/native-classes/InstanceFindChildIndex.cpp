// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::Instance::findChildIndex 00558ac0 (inactive). Called on the parent by LocalBackpackItem::render2d
// 005fb900 and BackpackItem render 005d05d0: the index of `child` in the children vector (+0x108), found by comparing
// shared_ptr<Instance> (the child's shared_from_this, enable_shared_from_this base +0xe4).
#include "v8tree/Instance.h"
#include <algorithm>

namespace RBX
{
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it = std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}
}
