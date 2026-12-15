// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: std::set<int> _Buyheadnode-style init; only the code up to the jmp at 0x54562a is shown.
// INFERRED: allocators sit at this+0xc (node alloc) and this+0x10 (pointer alloc).
// 00550e10: std::allocator<_Node>::allocate for std::set<int> nodes (cf. deallocate 00543610).
#include <set>
typedef std::_Tree_nod<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > SetIntNode;
// 00550e30: std::allocator<_Node*>::construct in _Buynode (xtree: _Alptr.construct(&_Left/_Parent/_Right(_Wherenode), 0)).
// disasm shows "add esp, 4" after each call, so these are cdecl; the inferred __thiscall convention does not match.
// _Tree node accessors: _Left field address (+0, AutoRecover_0054c630.cpp),
// _Parent (+4, Coll3_0054c640.cpp), _Right (+8, AutoRecover_00541da0.cpp).
extern "C" inline int fn_0054c630(int node) { return node; }
extern "C" inline int fn_0054c640(int node) { return node + 4; }
extern "C" inline int fn_00541da0(int node) { return node + 8; }

struct SetImpl {
    char pad[0xc];
    char nodeAlloc;   // +0xc
    char pad2[3];
    char ptrAlloc;    // +0x10
};

extern "C" void __fastcall fn_00545550(SetImpl* self, int unusedEdx)
{
    int node = (int)reinterpret_cast<std::allocator<SetIntNode>*>(&self->nodeAlloc)->allocate(1); // 00550e10
    int count = 0;
    int nullPtr = 0;

    int left = fn_0054c630(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(left), reinterpret_cast<SetIntNode*>(nullPtr)); // 00550e30
    ++count;

    int nullPtr2 = 0;
    int parent = fn_0054c640(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(parent), reinterpret_cast<SetIntNode*>(nullPtr2)); // 00550e30
    ++count;

    int nullPtr3 = 0;
    int right = fn_00541da0(node);
    reinterpret_cast<std::allocator<SetIntNode*>*>(&self->ptrAlloc)->construct(reinterpret_cast<SetIntNode**>(right), reinterpret_cast<SetIntNode*>(nullPtr3)); // 00550e30
}
