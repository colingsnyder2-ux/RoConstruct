// =============================================================================
// resource__Ogre_0057b020.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/resource__Ogre_0057b020.cpp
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

// INFERRED: minimal Resource layout (vptr + 0x64 bytes) so the flag lands at +0x68; the real class is in rgmain.
namespace Ogre
{
class Resource {
public:
    virtual void setBackgroundLoaded(bool bl);
    char pad[0x64];
    bool mIsBackgroundLoaded;
};
void Resource::setBackgroundLoaded(bool bl) { mIsBackgroundLoaded = bl; }
}
