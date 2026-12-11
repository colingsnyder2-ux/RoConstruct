// =============================================================================
// AutoRecover_007f27a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/AddrRange_007f2000-007f3fff.cpp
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

#pragma optimize("g", off)
struct HuffmanEncodingTreeNode;
namespace DataStructures
{
template <class T>
class CircularLinkedList {
public:
    CircularLinkedList();
    char pad[12];
};
}

// INFERRED: tag type for an in-place construction helper (no matching delete -> no EH cleanup)
struct InPlaceTag {};
inline void* operator new(unsigned int, InPlaceTag* p) { return p; }

// INFERRED: global list instance at 0x009738c4
extern DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_009738c4;
extern "C" void __cdecl fn_007fc6c0(void);
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static-initializer; the global is constructed in place by a direct call
extern "C" void fn_007f27a0(void)
{
    new ((InPlaceTag*)&g_009738c4) DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>();
    atexit(fn_007fc6c0);
}
