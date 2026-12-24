// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: 0044ae00 is a CRobloxApp member (thiscall on AfxGetApp(), ret 8, one shared_ptr<Script> by value); CRobloxApp.h
#include "PropertyGridItems2008.h"
#include "script/Script.h"

class CRobloxAppOpenScript : public CWinApp
{
public:
	void openScript(boost::shared_ptr<RBX::Script> script); // 0044ae00
};

void ScriptItem::OnInplaceButtonDown(CXTPPropertyGridInplaceButton*)
{
	const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end();
	    it != end; it++)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup& groups = grid->groups;
		RBX::SelectionGroup::iterator instances = groups.find(descriptor);
		if (instances != groupEnd)
		{
			for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator i = instances->second.begin(),
			                                                                    iend = instances->second.end();
			    i != iend; ++i)
				if (RBX::Script* script = dynamic_cast<RBX::Script*>(i->get()))
					static_cast<CRobloxAppOpenScript*>(AfxGetApp())->openScript(RBX::shared_from(script));
		}
	}
}
