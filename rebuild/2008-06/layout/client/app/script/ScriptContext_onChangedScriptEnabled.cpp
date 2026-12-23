// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/ScriptContext.h"
#include "script/Script.h"
#include <string>

void RBX::ScriptContext::onChangedScriptEnabled(const Reflection::PropertyDescriptor&)
{
	if (scriptsDisabled)
		startPendingScripts();
}

// INFERRED: caller (CRobloxTreeCtrl::OnLButtonDblClk) declares the result as shared_ptr<Instance>; Script* converts implicitly.
boost::shared_ptr<RBX::Instance> sub_004236d0(const boost::shared_ptr<RBX::Instance>& source)
{
	return boost::dynamic_pointer_cast<RBX::Script>(source);
}

struct Name {
	int pad;
	std::string value;
	const char* text() const;
};
const char* Name::text() const { return value.c_str(); }
