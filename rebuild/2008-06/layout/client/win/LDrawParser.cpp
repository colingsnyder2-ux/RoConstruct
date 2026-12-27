// LDrawParser.cpp
// Converts LDraw model files into a Lua script that builds the parts.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/LDrawParser.h"
#include "util/LDrawEntities.h"
#include <fstream>

namespace RBX
{
	namespace LDraw2Lua
	{
		extern std::auto_ptr<LDraw2RobloxMapRoot> currentMap;
		std::string resolveMapPath(const char*);
		typedef char MapRootSize[sizeof(LDraw2RobloxMapRoot) == 0x7c ? 1 : -1];
		typedef char ParserSize[sizeof(LDrawParser) == 0x20 ? 1 : -1];

		LDrawParser::LDrawParser(const char* path) : fileName(path)
		{
			if (!currentMap.get())
				currentMap.reset(new LDraw2RobloxMapRoot(resolveMapPath("fonts\\LDraw2RobloxMap.xml")));
		}

		LDrawParser::~LDrawParser() {}

		typedef char LDrawPartSize[sizeof(LDrawCommand) == 0x90 ? 1 : -1];

		// Reads the LDraw file and writes the whole Lua script.
		void LDrawParser::parse(std::ostream& out)
		{
			out << "-- " << "Roblox LDraw2Lua Conversion" << "\n";
			out << "-- " << "FileName: " << fileName.c_str() << "\n";
			out << "\n";
			LuaWriter model("LDrawModel");
			{
				std::ifstream file(fileName.c_str());
				char buffer[2048];
				if (!file.eof())
					do
					{
						int type;
						file >> type;
						if (type == 1)
						{
							LDrawCommand* part = new LDrawCommand(currentMap.get());
							part->type = 1;
							int color = -1;
							file >> color;
							part->color = color;
							double value = 0.0;
							file >> value;
							part->values[0] = value;
							file >> value;
							part->values[1] = value;
							file >> value;
							part->values[2] = value;
							file >> value;
							part->values[3] = value;
							file >> value;
							part->values[4] = value;
							file >> value;
							part->values[5] = value;
							file >> value;
							part->values[6] = value;
							file >> value;
							part->values[7] = value;
							file >> value;
							part->values[8] = value;
							file >> value;
							part->values[9] = value;
							file >> value;
							part->values[10] = value;
							file >> value;
							part->values[11] = value;
							file.getline(buffer, 2000);
							std::string line(buffer);
							part->setName(line.substr(line.find_first_not_of(" ", 0), line.size()));
							model.add(part);
						}
						else
						{
							file.getline(buffer, 2000);
						}
					} while (!file.eof());
			}
			model.writeLua(out);
		}
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	namespace LDraw2Lua
	{
		// Writes the Lua for one part line or sub model reference.
		bool LDrawCommand::writeLua(std::ostream& out, std::string parent) const
		{
			if (type == 1)
			{
				LDraw2RobloxPartMap* entry = output->findPartCaseInsensitive(name);
				if (entry)
				{
					NativeRobloxPart* part = entry->getPart();
					if (part)
					{
						writeShape(out, part);
						writeColor(out);
						writeTransform(out, part->offset);
						writeParent(out, parent);
						out << "\n";
						return true;
					}
				}
			}
			return false;
		}

		// Writes the part's brick colour.
		bool LDrawCommand::writeColor(std::ostream& out) const
		{
			out << "part.BrickColor = BrickColor.new( " << output->mapColor(color) << " )";
			out << "\n";
			return true;
		}

		// Writes the parent assignment and joint creation.
		bool LDrawCommand::writeParent(std::ostream& out, std::string parent) const
		{
			out << "part.Parent = " << parent.c_str();
			out << "\n";
			out << "part:MakeJoints()";
			out << "\n";
			return false;
		}

		// Writes part creation with name, shape and size.
		bool LDrawCommand::writeShape(std::ostream& out, const NativeRobloxPart* part) const
		{
			out << "-- " << "Part Description -------------------------------------" << "\n";
			out << "part = Instance.new(\"Part\")" << "\n";
			std::string label = name.substr(0, name.find_first_of(".", 0));
			out << "part.Name = \"" << label.c_str() << "\"" << "\n";
			int shape = part->shape;
			out << "part.Shape = " << shape << "\n";
			if (shape != 0 && shape != 2)
			{
				int formFactor = part->formFactor;
				out << "part.FormFactor = " << formFactor << "\n";
			}
			else
				out << "part.FormFactor = 0  -- symmetric" << "\n";
			out << "part.Size = Vector3.new(" << part->size.c_str() << ")" << "\n";
			return true;
		}

		// Converts LDraw coordinates and rotation into a CFrame statement.
		bool LDrawCommand::writeTransform(std::ostream& out, std::string offset) const
		{
			double value = atof(offset.c_str());
			double px = values[0] * 0.05;
			double py = values[1] * -0.05 - value;
			double pz = values[2] * -0.05;
			double r00 = values[3], r01 = values[4], r02 = values[5];
			double r10 = values[6], r11 = values[7], r12 = values[8];
			double r20 = values[9], r21 = values[10], r22 = values[11];
			out << "part.CFrame = CFrame.new(" << px << "," << py << "," << pz << "," << r00 << "," << r01 << "," << r02
			    << "," << r10 << "," << r11 << "," << r12 << "," << r20 << "," << r21 << "," << r22 << ")";
			out << "\n";
			return false;
		}
	}
}

#pragma float_control(pop)
