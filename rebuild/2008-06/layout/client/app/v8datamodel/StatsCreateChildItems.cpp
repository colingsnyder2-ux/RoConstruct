// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Stats.h"
#include "util/Name.h"

namespace RBX
{
	namespace Stats
	{
		template<>
		Item* Item::createChildItem<float>(const char* name, boost::function0<float> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<float>, boost::function0<float> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

		template<>
		Item* Item::createChildItem<double>(const char* name, boost::function0<double> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<double>, boost::function0<double> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

	}
}
