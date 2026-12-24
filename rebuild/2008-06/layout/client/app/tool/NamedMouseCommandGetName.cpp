// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/ToolsArrow.h"

namespace RBX
{
	template<>
	const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
	{
		return Name::declare<sBoxSelectCommand>();
	}
}
