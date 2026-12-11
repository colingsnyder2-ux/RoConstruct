// =============================================================================
// LDrawParser__LDrawEntityLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/LDrawParser__LDrawEntityLifetime.cpp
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
LDrawItem::~LDrawItem() {}
LDrawModel::LDrawModel(const char* value) : name(value) {}
LDrawModel::~LDrawModel()
{
    unsigned int count = items.size();
    for (unsigned int i = 0; i < count; ++i) {
        LDrawItem* item = items.at(i);
        if (item) delete item;
    }
    items.erase(items.begin(), items.end());
}
void LDrawModel::add(LDrawItem* item) { LDrawItem* copy = item; items.push_back(copy); }

LDrawPart::LDrawPart(LDraw2RobloxMapRoot* owner) : output(owner)
{
    values[0] = 0.0; values[1] = 0.0; values[2] = 0.0; values[3] = 0.0;
    type = 0;
    values[4] = 0.0;
    color = 0;
    values[5] = 0.0; values[6] = 0.0; values[7] = 0.0; values[8] = 0.0;
    values[9] = 0.0; values[10] = 0.0; values[11] = 0.0;
    (void)std::string(""); // The original constructs and discards this temporary.
}
} }

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::LDraw2Lua::LDrawItem *> >;
template class std::_Vector_iterator<RBX::LDraw2Lua::LDrawItem *,std::allocator<RBX::LDraw2Lua::LDrawItem *> >;
