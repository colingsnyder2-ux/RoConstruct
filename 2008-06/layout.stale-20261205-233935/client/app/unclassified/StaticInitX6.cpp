// =============================================================================
// StaticInitX6.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StaticInitX6.cpp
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

namespace DataStructures
{
template <class T> struct CircularLinkedList {
	__declspec(noinline) CircularLinkedList(); __declspec(noinline) ~CircularLinkedList();
	void* root; void* pos; void* last;
};
template <class T> CircularLinkedList<T>::CircularLinkedList() { root = 0; pos = 0; last = 0; }
template <class T> CircularLinkedList<T>::~CircularLinkedList() {}
}
struct HuffmanEncodingTreeNode;
template struct DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>;
DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_huffmanList;
