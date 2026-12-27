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

		LDraw2RobloxColorMap* LDraw2RobloxMapRoot::findColor(int color)
		{
			std::map<int, LDraw2RobloxColorMap*>::iterator it = colors.find(color);
			return it != colors.end() ? it->second : NULL;
		}

		int LDraw2RobloxMapRoot::mapColor(int color)
		{
			LDraw2RobloxColorMap* map = findColor(color);
			return map ? map->robloxCode : 1;
		}

		std::string LDraw2RobloxPartMap::getFilename() const
		{
			return filename;
		}

		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPart(const std::string& name)
		{
			std::map<std::string, LDraw2RobloxPartMap*>::iterator it = parts.find(name);
			return it != parts.end() ? it->second : NULL;
		}

		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPartCaseInsensitive(const std::string& name)
		{
			std::string lower(name);
			std::transform(lower.begin(), lower.end(), lower.begin(), tolower);
			return findPart(lower);
		}

		NativeRobloxPart* LDraw2RobloxPartMap::getPart()
		{
			return parts.size() > 0 ? &parts.at(0) : NULL;
		}

		void LDraw2RobloxMapRoot::addPartMap(LDraw2RobloxPartMap* part)
		{
			std::string filename = part->getFilename();
			std::transform(filename.begin(), filename.end(), filename.begin(), tolower);
			LDraw2RobloxPartMap* previous = findPart(filename);
			if (previous)
				delete previous;
			parts[filename] = part;
		}

		int LDraw2RobloxMapRoot::readFidelity(std::string value)
		{
			if (stringCompareNoCase(value, "exact") == 0)
				return 0;
			if (stringCompareNoCase(value, "close") == 0)
				return 1;
			return 2;
		}

		int LDraw2RobloxMapRoot::readShape(std::string value)
		{
			if (stringCompareNoCase(value, "ball") == 0)
				return 0;
			if (stringCompareNoCase(value, "block") == 0)
				return 1;
			if (stringCompareNoCase(value, "cylinder") == 0)
				return 2;
			return 999;
		}

		int LDraw2RobloxMapRoot::readFormFactor(std::string value)
		{
			if (stringCompareNoCase(value, "symmetric") == 0)
				return 0;
			if (stringCompareNoCase(value, "brick") == 0)
				return 1;
			return 2;
		}

		LuaObjectWriter::~LuaObjectWriter() {}

		LuaWriter::LuaWriter(const char* value) : name(value) {}

		void LuaWriter::add(LuaObjectWriter* item)
		{
			LuaObjectWriter* copy = item;
			items.push_back(copy);
		}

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
