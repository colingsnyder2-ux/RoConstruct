// =============================================================================
// StdMap_unsigned_AxisAlignedBox_subscript.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/StdMap_unsigned_AxisAlignedBox_subscript.cpp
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

// INFERRED: map<unsigned, V>::operator[] where V holds an Ogre AxisAlignedBox; V is modelled as an opaque blob.
extern "C" int __fastcall fn_006976f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

struct Node {
    Node* left;
    Node* parent;
    Node* right;
    unsigned key;
    char value[0x2c];
    char pad[1];
    char isnil;
};

struct Map {
    void* proxy;
    Node* head;
};

struct Pair {
    unsigned key;
    char value[0x2c];
};

extern "C" void* __fastcall fn_006999f0(Map* self, int unusedEdx, unsigned* keyp)
{
    Node* head = self->head;
    Node* bound = head;
    Node* n = head->parent;
    while (!n->isnil) {
        if (n->key < *keyp) {
            n = n->right;
        } else {
            bound = n;
            n = n->left;
        }
    }
    if (bound == self->head || *keyp < bound->key) {
        Pair p;
        char ret[8];
        p.key = *keyp;
        int* r = (int*)(void*)fn_006976f0(self, 0, (int)ret, (int)self->proxy, (int)bound, (int)&p);
        bound = (Node*)r[1];
    }
    return (char*)bound + 0x10;
}
