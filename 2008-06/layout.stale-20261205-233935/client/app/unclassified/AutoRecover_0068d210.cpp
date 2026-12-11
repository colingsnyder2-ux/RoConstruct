// =============================================================================
// AutoRecover_0068d210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068d210.cpp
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

// The original calls this through the import pointer at 0x802890, so it is declared dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is an MSVC 2008 std::set/map iterator operator++ (checked iterator).
// Layout: [0] = container/proxy pointer, [4] = current node pointer.
struct RbNode {
    RbNode* left;    // +0
    RbNode* parent;  // +4
    RbNode* right;   // +8
    char    pad[0x39 - 0xc];
    char    isnil;   // +0x39
};

struct RbIter {
    void*   cont;
    RbNode* ptr;
};

extern "C" void __fastcall fn_0068d210(RbIter* self, int unusedEdx)
{
    if (self->cont == 0)
        _invalid_parameter_noinfo();

    RbNode* node = self->ptr;
    if (node->isnil) {
        _invalid_parameter_noinfo();
        return;
    }

    RbNode* r = node->right;
    if (!r->isnil) {
        RbNode* n = r;
        RbNode* l = n->left;
        while (!l->isnil) {
            n = l;
            l = n->left;
        }
        self->ptr = n;
        return;
    }

    RbNode* p = node->parent;
    while (!p->isnil && self->ptr == p->right) {
        self->ptr = p;
        p = p->parent;
    }
    self->ptr = p;
}
