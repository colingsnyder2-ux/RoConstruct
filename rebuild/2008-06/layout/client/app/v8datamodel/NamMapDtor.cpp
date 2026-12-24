// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Name.h"

namespace RBX
{
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}
