// =============================================================================
// AutoRecover_004dd7a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dd7a0.cpp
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

namespace Ogre
{
struct Vector3 {
    float x, y, z;
};
}

// INFERRED: empty tag struct passed by value (std::_Scalar_ptr_iterator_tag style)
struct UninitCopyTag {};

// INFERRED: std::_Uninit_copy<const Vector3*, Vector3*, allocator<Vector3>> argument layout from the push sequence
extern "C" Ogre::Vector3* __cdecl fn_004dc670(const Ogre::Vector3* first,
                                              const Ogre::Vector3* last,
                                              Ogre::Vector3* dest,
                                              void* alloc,
                                              Ogre::Vector3* dest2,
                                              UninitCopyTag tag);

// INFERRED: object is a vector-like container with its allocator at offset 8
extern "C" Ogre::Vector3* __fastcall fn_004dd7a0(void* self, int unusedEdx,
                                                 const Ogre::Vector3* first,
                                                 const Ogre::Vector3* last,
                                                 Ogre::Vector3* dest)
{
    UninitCopyTag tag;
    return fn_004dc670(first, last, dest, (char*)self + 8, dest, tag);
}
