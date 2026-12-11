// =============================================================================
// X4_buynode_vc9.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/X4_buynode_vc9.cpp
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

#include <memory>
#include <new>
struct Node { Node *L, *P, *R; char c, isnil; int val[8];  // INFERRED: 0x30 node = 3 ptrs + 2 chars + 28-byte value
  Node(Node* l, Node* p, Node* r, const int* v, char cc) : L(l), P(p), R(r), c(cc), isnil(0) { for (int i=0;i<7;i++) val[i]=v[i]; } };
struct TreeLike {
  int pad0, pad1, pad2;               // INFERRED: _Alnod at +0xc (iterator/proxy fields before it)
  std::allocator<Node> _Alnod;
  Node* _Buynode(Node* l, Node* p, Node* r, const int* v, char c)
  { Node* w = _Alnod.allocate(1);
    try { new (w) Node(l, p, r, v, c); } catch (...) { _Alnod.deallocate(w, 1); throw; }
    return w; }
};
Node* use(TreeLike& t, Node* a, const int* v) { return t._Buynode(a, a, a, v, 0); }
