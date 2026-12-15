// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// Stats::Item non-template methods (WorkspaceStatsNativeUnit closure).
#include "v8datamodel/Stats.h"
#include "util/Name.h"

namespace RBX {
namespace Stats {

Item* Item::createChildItem(const char* name)
{
	boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
	{
		std::string s(name);
		item->setName(s);
	}
	item->setParent(this);
	return item.get();
}

}
}
