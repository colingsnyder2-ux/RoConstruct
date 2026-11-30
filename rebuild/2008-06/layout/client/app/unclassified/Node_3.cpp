// =============================================================================
// AutoRecover_0069fd20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fd20.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <vector>

namespace Ogre
{
    class Light;

    class Node
    {
    public:
        virtual const std::vector<Light*>& getLights() const;
    };

    // INFERRED: This is a thunk/import that jumps to the actual implementation
    // The disassembly shows jmp dword ptr [0x80414c] which is an import table entry
    extern "C" const std::vector<Light*>& (__thiscall *g_0080414c)(const Node*);

    const std::vector<Light*>& Node::getLights() const
    {
        // INFERRED: Call through the import table pointer
        return g_0080414c(this);
    }
}
