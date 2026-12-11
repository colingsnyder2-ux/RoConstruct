// =============================================================================
// R2_UninitStd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/R2_UninitStd.cpp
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

// INFERRED: Ogre::CompositorInstance::RenderSystemOperation is a unit-local stub (only its mangled name matters).
#include <memory>
#include <utility>
namespace Ogre { class CompositorInstance { public: class RenderSystemOperation {}; }; }
typedef std::pair<int, Ogre::CompositorInstance::RenderSystemOperation*> P1_;
typedef std::pair<unsigned int, unsigned int> P2_;
template P1_* std::_Uninit_copy<P1_*, P1_*, std::allocator<P1_> >(
    P1_*,
    P1_*,
    P1_*,
    std::allocator<P1_>&,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
template void std::_Uninit_fill_n<P2_*, unsigned int, P2_, std::allocator<P2_> >(
    P2_*,
    unsigned int,
    const P2_&,
    std::allocator<P2_>&,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
