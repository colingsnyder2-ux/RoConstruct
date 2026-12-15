// 2008 Name::lookup(std::string) body from the matching client Name.cpp.
#include "util/Name.h"
#include "util/Debug.h"

namespace RBX
{
	const Name& Name::lookup(const std::string& name)
	{
		RBXASSERT(name.size() < 50);
		boost::mutex::scoped_lock lock(mutex());
		NamMap::iterator found = namMap().find(name);
		return found == namMap().end() ? getNullName() : *found->second;
	}
}
