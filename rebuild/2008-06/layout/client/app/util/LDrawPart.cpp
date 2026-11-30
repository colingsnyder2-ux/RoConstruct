#include "util/LDrawEntities.h"

namespace RBX { namespace LDraw2Lua {
bool LDrawPart::writeColor(std::ostream& out) const
{
    out << "part.BrickColor = BrickColor.new( " << output->mapColor(color) << " )";
    out << "\n";
    return true;
}
} }

namespace RBX { namespace LDraw2Lua {
bool LDrawPart::writeParent(std::ostream& out, std::string parent) const
{
    out << "part.Parent = " << parent.c_str();
    out << "\n";
    out << "part:MakeJoints()";
    out << "\n";
    return false;
}
} }

namespace RBX { namespace LDraw2Lua {
bool LDrawPart::writeShape(std::ostream& out, const NativeRobloxPart* part) const
{
    out << "-- " << "Part Description -------------------------------------" << "\n";
    out << "part = Instance.new(\"Part\")" << "\n";
    std::string label = name.substr(0, name.find_first_of(".", 0));
    out << "part.Name = \"" << label.c_str() << "\"" << "\n";
    int shape = part->shape;
    out << "part.Shape = " << shape << "\n";
    if (shape != 0 && shape != 2) {
        int formFactor = part->formFactor;
        out << "part.FormFactor = " << formFactor << "\n";
    } else
        out << "part.FormFactor = 0  -- symmetric" << "\n";
    out << "part.Size = Vector3.new(" << part->size.c_str() << ")" << "\n";
    return true;
}
} }
