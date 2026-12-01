// =============================================================================
// AutoRecover_004db130.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004db130.cpp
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

// INFERRED: layout from the disassembly offsets. Registry = singleton holding a hash bucket array
// (+4 count, +8 buckets, +0xc capacity), a mutex at +0x10 and two std::map-style trees at +0x1c / +0x3c.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree {
    int pad[6];
    TreeNode* head;
    int size;
};

struct Registry {
    int unused0;
    int count;
    void* buckets;
    int capacity;
    char mutex[12];
    Tree decals;
    Tree textures;
};

extern "C" {
void fn_004d9810();
void fn_00557330(void (*fn)(), long* flag);
void __fastcall fn_00563090(void* mutex, int unusedEdx);
void __fastcall fn_005630e0(void* mutex, int unusedEdx);
int __fastcall fn_004d8ea0(void* self, int unusedEdx);
void* fn_00508580(unsigned size, unsigned align);
void fn_00508a30(void* p, unsigned char value, unsigned count);
void __fastcall fn_004d83e0(Tree* self, int unusedEdx, TreeNode* root);
void __fastcall fn_004d8470(Tree* self, int unusedEdx, TreeNode* root);
extern Registry* g_registry_0097272c;
extern long g_registryOnce_00972744;
}

namespace {
struct Lock {
    void* m;
    explicit Lock(void* mutex) : m(mutex) { fn_00563090(m, 0); }
    ~Lock() { fn_005630e0(m, 0); }
};

void resetTree(Tree* t) {
    TreeNode* head = t->head;
    head->parent = head;
    t->size = 0;
    head->left = head;
    t->head->right = t->head;
}
}

extern "C" void fn_004db130()
{
    fn_00557330(fn_004d9810, &g_registryOnce_00972744);
    Registry* r = g_registry_0097272c;
    Lock lock(r->mutex);

    fn_004d8ea0(r, 0);
    r->capacity = 0x14;
    r->count = 0;
    r->buckets = fn_00508580(0x50, 0x10);
    fn_00508a30(r->buckets, 0, r->capacity * 4);

    fn_004d83e0(&r->decals, 0, r->decals.head->parent);
    resetTree(&r->decals);

    fn_004d8470(&r->textures, 0, r->textures.head->parent);
    resetTree(&r->textures);
}
