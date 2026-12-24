// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/LDrawEntities.h"
#include <string>
#include <cctype>

namespace RBX
{
	namespace LDraw2Lua
	{
		void LuaWriter::writeLua(std::ostream& out) const
		{
			if (items.size() > 0)
			{
				out << "-- " << "Get the current workspace" << "\n";
				out << "local w = game:service(\"Workspace\")" << "\n";
				out << "\n";
				out << "-- " << "Create a new model" << "\n";
				out << "m = Instance.new(\"Model\")" << "\n";
				out << "m.Name = \"" << name.c_str() << "\"" << "\n";
				out << "m.Parent = w" << "\n";
				out << "\n";
				size_t count = items.size();
				for (size_t i = 0; i < count; ++i)
					items.at(i)->writeLua(out, "m");
			}
		}
	}
}

template class std::_Vector_const_iterator<RBX::LDraw2Lua::LuaObjectWriter*,
    std::allocator<RBX::LDraw2Lua::LuaObjectWriter*> >;
template class std::vector<RBX::LDraw2Lua::LuaObjectWriter*, std::allocator<RBX::LDraw2Lua::LuaObjectWriter*> >;

int stringCompareNoCase(const std::string& left, const std::string& right)
{
	std::string::const_iterator a = left.begin();
	std::string::const_iterator b = right.begin();
	while (a != left.end() && b != right.end())
	{
		if (::toupper(*a) != ::toupper(*b))
			return ::toupper(*a) < ::toupper(*b) ? -1 : 1;
		++a;
		++b;
	}
	unsigned int leftSize = left.size(), rightSize = right.size();
	if (leftSize == rightSize)
		return 0;
	return leftSize < rightSize ? -1 : 1;
}
