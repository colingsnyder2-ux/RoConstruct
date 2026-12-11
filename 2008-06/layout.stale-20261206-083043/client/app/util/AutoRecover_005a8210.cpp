// =============================================================================
// AutoRecover_005a8210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a8210.cpp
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

#include <string>

namespace RBX
{

class Guid {
public:
    // INFERRED: scope node layout; string lives at +4 per the disassembly
    struct Scope {
        int reserved;
        std::string name;
    };

    struct Data {
        const Scope* scope;
        int index;

        bool operator<(const Data& other) const;
    };
};

bool Guid::Data::operator<(const Data& other) const
{
    // INFERRED: operand order and switch shape chosen to match load order and block layout
    const Scope* o = other.scope;
    const Scope* s = scope;
    if (s != o)
    {
        int c = s->name.compare(o->name);
        switch (c)
        {
        case -1:
            return true;
        case 0:
            break;
        default:
            return false;
        }
    }
    return index < other.index;
}

} // namespace RBX
