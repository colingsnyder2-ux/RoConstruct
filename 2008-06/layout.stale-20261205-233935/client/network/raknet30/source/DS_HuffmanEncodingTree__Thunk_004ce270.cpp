// =============================================================================
// DS_HuffmanEncodingTree__Thunk_004ce270.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/raknet30/source/DS_HuffmanEncodingTree__Thunk_004ce270.cpp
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

#include "../../../../../native-classes/HuffmanEncodingTree.cpp"
// INFERRED: 004ce270 is a 5-byte jump to DataStructures::CircularLinkedList<struct HuffmanEncodingTreeNode *>::Clear; the forwarder name and owner are placeholders.
struct Thunk_004ce270 : DataStructures::CircularLinkedList<struct HuffmanEncodingTreeNode *> { void sub_004ce270(); };
void Thunk_004ce270::sub_004ce270() { DataStructures::CircularLinkedList<struct HuffmanEncodingTreeNode *>::Clear(); }
