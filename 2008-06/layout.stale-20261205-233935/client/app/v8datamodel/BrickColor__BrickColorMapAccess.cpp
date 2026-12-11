// =============================================================================
// BrickColor__BrickColorMapAccess.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BrickColor__BrickColorMapAccess.cpp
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

#include "v8datamodel/BrickColor.h"
#include <cstdlib>

namespace RBX
{
G3D::Color4uint8 BrickColor::color4uint8() const
{
    return BrickMap::singleton().map1.find(number)->second;
}

BrickColor BrickColor::closest(G3D::Color4uint8 color)
{
    Number number = lego_194;
    int closestDistance = 10000;
    std::map<Number, G3D::Color4uint8>::iterator it = BrickMap::singleton().map1.begin();
    std::map<Number, G3D::Color4uint8>::iterator end = BrickMap::singleton().map1.end();
    for (; it != end; ++it) {
        int distance = abs(it->second.r - color.r);
        distance += abs(it->second.g - color.g);
        distance += abs(it->second.b - color.b);
        if (distance < closestDistance) {
            number = it->first;
            if (distance == 0) break;
            closestDistance = distance;
        }
    }
    return BrickColor(number);
}
}
