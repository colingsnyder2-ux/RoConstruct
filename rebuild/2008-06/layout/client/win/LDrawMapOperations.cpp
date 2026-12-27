// LDrawMapOperations.cpp
// Small constructors and accessors for LDraw color maps, part maps and commands.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <algorithm>
#include "util/LDrawEntities.h"

int stringCompareNoCase(const std::string&, const std::string&);

namespace RBX
{
	namespace LDraw2Lua
	{
		LDraw2RobloxColorMap::~LDraw2RobloxColorMap() {}

		LDraw2RobloxPartMap::~LDraw2RobloxPartMap() {}

		LDraw2RobloxColorMap::LDraw2RobloxColorMap(int ldraw, int roblox) : ldrawCode(ldraw), robloxCode(roblox) {}

		NativeRobloxPart::NativeRobloxPart(int shape, int formFactor, std::string size, std::string offset)
		    : shape(shape),
		      formFactor(formFactor),
		      size(size),
		      offset(offset)
		{
		}

		LDraw2RobloxPartMap::LDraw2RobloxPartMap(
		    std::string name, std::string description, std::string filename, int fidelity)
		    : name(name),
		      description(description),
		      filename(filename),
		      fidelity(fidelity)
		{
		}

		void LDraw2RobloxPartMap::addPart(const NativeRobloxPart& part)
		{
			parts.push_back(part);
		}

		std::string LDraw2RobloxPartMap::getFilename() const
		{
			return filename;
		}

		NativeRobloxPart* LDraw2RobloxPartMap::getPart()
		{
			return parts.size() > 0 ? &parts.at(0) : NULL;
		}

		LuaObjectWriter::~LuaObjectWriter() {}

	// Zeroes the command's type, color and numeric values.
	LDrawCommand::LDrawCommand(LDraw2RobloxMapRoot* owner) : output(owner)
	{
		values[0] = 0.0;
		values[1] = 0.0;
		values[2] = 0.0;
		values[3] = 0.0;
		type = 0;
		values[4] = 0.0;
		color = 0;
		values[5] = 0.0;
		values[6] = 0.0;
		values[7] = 0.0;
		values[8] = 0.0;
		values[9] = 0.0;
		values[10] = 0.0;
		values[11] = 0.0;
		(void)std::string(""); // The original constructs and discards this temporary.
	}
}
}
