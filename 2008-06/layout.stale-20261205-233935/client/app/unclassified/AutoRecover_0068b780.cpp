// =============================================================================
// AutoRecover_0068b780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068b780.cpp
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

#include <new>

// INFERRED: no Ogre header excerpt was provided, so this is a minimal RenderQueue.
// Its real destructor is imported from rgmain, which matches the
// `call dword ptr [0x8047a0]` (??1RenderQueue@Ogre@@UAE@XZ) in the disassembly.
namespace Ogre
{

class RenderQueue {
public:
    __declspec(dllimport) virtual ~RenderQueue();
};

} // namespace Ogre

// The vector deleting destructor is compiler-generated and cannot be written in
// source. Instead I write its body by hand under the fn_<addr> convention, as the
// task instructions require for this function. It runs the non-virtual destructor,
// calls operator delete if (flags & 1), and returns this.
extern "C" void* __fastcall fn_0068b780(Ogre::RenderQueue* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::RenderQueue::~RenderQueue();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
