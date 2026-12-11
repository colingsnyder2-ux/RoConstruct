// =============================================================================
// visit__StaticInitX5.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/visit__StaticInitX5.cpp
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

// INFERRED: the two jmp-only initializers are void ctors of empty globals that tail-call the CS-getter functions.
namespace DataStructures
{
template <class T> struct CircularLinkedList {
	__declspec(noinline) CircularLinkedList();
	__declspec(noinline) ~CircularLinkedList();
	void* root; void* pos; void* last;
};
template <class T> CircularLinkedList<T>::CircularLinkedList() { root = 0; pos = 0; last = 0; }
}
struct HuffmanEncodingTreeNode;
template <class T> DataStructures::CircularLinkedList<T>::~CircularLinkedList() {}
template struct DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>;
#pragma optimize("gt", off)
DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_huffmanList;
#pragma optimize("g", on)

void sub_005c8aa0(); void sub_005c8b00();
struct InitA { InitA() { sub_005c8aa0(); } };
struct InitB { InitB() { sub_005c8b00(); } };
static InitA g_initA;
static InitB g_initB;
