// LDraw2RobloxMapRoot.cpp
// Loads the LDraw-to-Roblox color and part map from XML and writes converted models as Lua.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlSerializer.h"
#include <fstream>
#include "util/LDrawEntities.h"

static const char* stringChars(const std::string& value)
{
	const char* (std::string::*method)() const = &std::string::c_str;
	return (value.*method)();
}

extern const RBX::Name& tag_schema_version;
extern const RBX::Name& tag_color_map;
extern const RBX::Name& tag_color;
extern const RBX::Name& tag_ldraw_code;
extern const RBX::Name& tag_roblox_code;
extern const RBX::Name& tag_part_map;
extern const RBX::Name& tag_part;
extern const RBX::Name& tag_name;
extern const RBX::Name& tag_description;
extern const RBX::Name& tag_ldraw_filename;
extern const RBX::Name& tag_mapping_fidelity;
extern const RBX::Name& tag_roblox_part;
extern const RBX::Name& tag_shape;
extern const RBX::Name& tag_form_factor;
extern const RBX::Name& tag_size_vect3;
extern const RBX::Name& tag_y_offset;

namespace RBX
{
	namespace LDraw2Lua
	{
		// Parses the XML map file into version, color and part mappings.
		LDraw2RobloxMapRoot::LDraw2RobloxMapRoot(std::string filename) : path(filename)
		{
			const char* (std::string::*fileCString)() const = &std::string::c_str;
			std::ifstream input((path.*fileCString)());
			TextXmlParser parser(input.rdbuf());
			std::auto_ptr<XmlElement> root = parser.parse();
			const XmlElement* item = root->findFirstChildByTag(tag_schema_version);
			if (item)
				item->getValue(version);
			item = root->findFirstChildByTag(tag_color_map);
			if (item)
			{
				const XmlElement* color = item->findFirstChildByTag(tag_color);
				std::string text;
				while (color)
				{
					int found = 0;
					color->findFirstChildByTag(tag_name);
					item = color->findFirstChildByTag(tag_ldraw_code);
					int ldraw = -1;
					if (item)
					{
						++found;
						item->getValue(text);
						ldraw = atoi(stringChars(text));
					}
					item = color->findFirstChildByTag(tag_roblox_code);
					int roblox = -1;
					if (item)
					{
						++found;
						item->getValue(text);
						roblox = atoi(stringChars(text));
					}
					if (found == 2)
					{
						LDraw2RobloxColorMap* entry = new LDraw2RobloxColorMap(ldraw, roblox);
						LDraw2RobloxColorMap* previous = findColor(entry->getLDrawCode());
						if (previous)
							delete previous;
						colors[entry->getLDrawCode()] = entry;
					}
					color = color->nextSibling();
				}
			}
			item = root->findFirstChildByTag(tag_part_map);
			if (item)
			{
				const XmlElement* part = item->findFirstChildByTag(tag_part);
				while (part)
				{
					int found = 0;
					item = part->findFirstChildByTag(tag_name);
					std::string name("");
					if (item)
					{
						++found;
						item->getValue(name);
					}
					item = part->findFirstChildByTag(tag_description);
					std::string description("");
					if (item)
					{
						++found;
						item->getValue(description);
					}
					item = part->findFirstChildByTag(tag_ldraw_filename);
					std::string ldrawFilename("");
					if (item)
					{
						++found;
						item->getValue(ldrawFilename);
					}
					item = part->findFirstChildByTag(tag_mapping_fidelity);
					std::string fidelityText("");
					int fidelity = 2;
					if (item)
					{
						++found;
						item->getValue(fidelityText);
						fidelity = readFidelity(fidelityText);
					}
					LDraw2RobloxPartMap* entry = new LDraw2RobloxPartMap(name, description, ldrawFilename, fidelity);
					const XmlElement* child = part->findFirstChildByTag(tag_roblox_part);
					if (child)
					{
						++found;
						while (child)
						{
							int fields = 0;
							item = child->findFirstChildByTag(tag_shape);
							std::string text("");
							int shape = 999;
							if (item)
							{
								++fields;
								item->getValue(text);
								shape = readShape(text);
							}
							item = child->findFirstChildByTag(tag_form_factor);
							text = "";
							int formFactor = 0;
							if (item)
							{
								++fields;
								item->getValue(text);
								formFactor = readFormFactor(text);
							}
							item = child->findFirstChildByTag(tag_size_vect3);
							std::string size("");
							if (item)
							{
								++fields;
								item->getValue(size);
							}
							item = child->findFirstChildByTag(tag_y_offset);
							std::string offset("");
							if (item)
							{
								++fields;
								item->getValue(offset);
							}
							if (fields == 4)
								entry->addPart(NativeRobloxPart(shape, formFactor, size, offset));
							child = child->nextSibling();
						}
					}
					if (found == 5)
						addPartMap(entry);
					part = part->nextSibling();
				}
			}
		}

		// Frees all color and part mappings.
		LDraw2RobloxMapRoot::~LDraw2RobloxMapRoot()
		{
			std::map<int, LDraw2RobloxColorMap*>::iterator color;
			for (color = colors.begin(); color != colors.end(); ++color)
				delete color->second;
			std::map<std::string, LDraw2RobloxPartMap*>::iterator part;
			for (part = parts.begin(); part != parts.end(); ++part)
				delete part->second;
		}

		// Frees the queued object writers.
		LuaWriter::~LuaWriter()
		{
			unsigned int count = items.size();
			for (unsigned int i = 0; i < count; ++i)
			{
				LuaObjectWriter* p = items.at(i);
				if (p)
					delete p;
			}
			items.erase(items.begin(), items.end());
		}

		// Writes Lua that creates a model in the workspace containing the converted parts.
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

// Compares two strings ignoring case.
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

namespace RBX
{
	namespace LDraw2Lua
	{
		// Converts a fidelity name to its code.
		int LDraw2RobloxMapRoot::readFidelity(std::string value)
		{
			if (stringCompareNoCase(value, "exact") == 0)
				return 0;
			if (stringCompareNoCase(value, "close") == 0)
				return 1;
			return 2;
		}

		// Converts a shape name to its code.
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

		// Converts a form factor name to its code.
		int LDraw2RobloxMapRoot::readFormFactor(std::string value)
		{
			if (stringCompareNoCase(value, "symmetric") == 0)
				return 0;
			if (stringCompareNoCase(value, "brick") == 0)
				return 1;
			return 2;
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

		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPart(const std::string& name)
		{
			std::map<std::string, LDraw2RobloxPartMap*>::iterator it = parts.find(name);
			return it != parts.end() ? it->second : NULL;
		}

		// Finds a part mapping by lowercased name.
		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPartCaseInsensitive(const std::string& name)
		{
			std::string lower(name);
			std::transform(lower.begin(), lower.end(), lower.begin(), tolower);
			return findPart(lower);
		}

		// Stores a part mapping by lowercased filename, replacing any earlier one.
		void LDraw2RobloxMapRoot::addPartMap(LDraw2RobloxPartMap* part)
		{
			std::string filename = part->getFilename();
			std::transform(filename.begin(), filename.end(), filename.begin(), tolower);
			LDraw2RobloxPartMap* previous = findPart(filename);
			if (previous)
				delete previous;
			parts[filename] = part;
		}

		LuaWriter::LuaWriter(const char* value) : name(value) {}

		void LuaWriter::add(LuaObjectWriter* item)
		{
			LuaObjectWriter* copy = item;
			items.push_back(copy);
		}
	}
}
