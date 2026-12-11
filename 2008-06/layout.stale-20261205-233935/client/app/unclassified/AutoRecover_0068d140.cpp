// =============================================================================
// AutoRecover_0068d140.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068d140.cpp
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

// INFERRED: this is std::_Tree::_Rrotate (MSVC 2008 std::map/set red-black tree).
// The node layout and the tree object layout below are local stand-ins, not taken from a header.
struct RbNode {
    RbNode* _Left;     // +0
    RbNode* _Parent;   // +4
    RbNode* _Right;    // +8
    char    _pad[0x2C];
    char    _Color;    // +0x38
    char    _Isnil;    // +0x39
};

struct RbTree {
    char    _pad[0x18];
    RbNode* _Myhead;   // +0x18
};

extern "C" void __fastcall fn_0068d140(RbTree* self, int unusedEdx, RbNode* _Wherenode)
{
    RbNode* _Pnode = _Wherenode->_Left;
    _Wherenode->_Left = _Pnode->_Right;
    if (!_Pnode->_Right->_Isnil)
        _Pnode->_Right->_Parent = _Wherenode;
    _Pnode->_Parent = _Wherenode->_Parent;

    RbNode* head = self->_Myhead;
    if (_Wherenode == head->_Parent)
        head->_Parent = _Pnode;
    else if (_Wherenode == _Wherenode->_Parent->_Right)
        _Wherenode->_Parent->_Right = _Pnode;
    else
        _Wherenode->_Parent->_Left = _Pnode;

    _Pnode->_Right = _Wherenode;
    _Wherenode->_Parent = _Pnode;
}
