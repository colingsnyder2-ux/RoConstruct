// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Guid.h"
#include <string>
extern const RBX::Name* localScope;

void initLocalScope()
{
	std::string guid;
	RBX::Guid::generateGUID(guid);
	localScope = &RBX::Name::declare(guid.c_str(), -1);
}
