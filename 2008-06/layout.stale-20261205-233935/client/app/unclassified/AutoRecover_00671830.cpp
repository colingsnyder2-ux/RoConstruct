// =============================================================================
// AutoRecover_00671830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00671830.cpp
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

// INFERRED: no CRT header is included, so the CRT import is declared here (called via the IAT, as in the disassembly).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from the disassembly (std::_Tree map with checked iterators)
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct TreeIter {
    void* cont;       // proxy / container pointer, compared with tree[0]
    TreeNode* node;
};

struct TreeObj {
    void* proxy;      // +0x00
    int pad[5];       // +0x04..+0x17
    TreeNode* head;   // +0x18
    int size;         // +0x1c
};

extern "C" void __fastcall fn_00671160(TreeObj* self, int unusedEdx, TreeNode* n);          // _Erase
extern "C" void __fastcall fn_00409f60(TreeIter* it, int unusedEdx);                        // _Inc
extern "C" void* __fastcall fn_00670a50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                        void* cont, TreeNode* node);                        // erase(it)

extern "C" TreeIter* __fastcall fn_00671830(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* firstCont, TreeNode* firstNode,
                                            void* lastCont, TreeNode* lastNode)
{
    TreeIter first;
    first.cont = firstCont;
    first.node = firstNode;
    TreeNode* begin = self->head->left;

    if (!first.cont || first.cont != self->proxy)
        _invalid_parameter_noinfo();

    if (first.node == begin) {
        TreeNode* head = self->head;
        if (!lastCont || lastCont != self->proxy)
            _invalid_parameter_noinfo();
        if (lastNode == head) {
            fn_00671160(self, 0, self->head->parent);
            self->head->parent = self->head;
            self->size = 0;
            self->head->left = self->head;
            self->head->right = self->head;
            ret->node = self->head->left;
            ret->cont = self->proxy;
            return ret;
        }
    }

    for (;;) {
        if (!first.cont || first.cont != lastCont)
            _invalid_parameter_noinfo();
        TreeNode* n = first.node;
        if (n == lastNode)
            break;
        fn_00409f60(&first, 0);
        TreeIter tmp;
        fn_00670a50(self, 0, &tmp, first.cont, n);
    }
    ret->cont = self->proxy;
    ret->node = first.node;
    return ret;
}
