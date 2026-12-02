// =============================================================================
// LDrawPart.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/LDrawPart.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
