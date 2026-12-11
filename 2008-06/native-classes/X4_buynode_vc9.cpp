// native-flags: /Od /Ob0 /GS /EHsc /MD /D_DLL
// STOPGAP X4: 0054fb80 is the VC9-style std::_Tree::_Buynode (exe STL = 21022 xtree); rc.py's STL is VC8-style,
// so the body is spelled out in a local class with the same member layout. Not the original std template.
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
