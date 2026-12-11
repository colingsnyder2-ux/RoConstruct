// =============================================================================
// AutoRecover_0069fc90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fc90.cpp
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

// INFERRED: no Ogre header is available, so a minimal import-only declaration of
// Ogre::DataStream is provided. The target is a bare "jmp [IAT]" thunk to the
// imported virtual member
// ?getAsString@DataStream@Ogre@@UAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
namespace Ogre
{
    class __declspec(dllimport) DataStream {
    public:
        virtual std::string getAsString();
    };
}

// INFERRED: thunk forwarding (this in ecx, hidden return pointer on the stack) to the
// imported member via a qualified, non-virtual call.
extern "C" std::string fn_0069fc90(Ogre::DataStream* self)
{
    return self->Ogre::DataStream::getAsString();
}
