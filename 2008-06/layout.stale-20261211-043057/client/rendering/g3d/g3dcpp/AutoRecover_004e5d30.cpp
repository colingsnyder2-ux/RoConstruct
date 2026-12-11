// =============================================================================
// AutoRecover_004e5d30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004e5d30.cpp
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

struct fn_Vec3 { float x, y, z; };

// INFERRED: G3D::Table<Vector3,T> node layout from disassembly offsets; value type unknown, int used
struct fn_Node {
    unsigned hash;      // +0
    fn_Vec3 key;        // +4
    int value;          // +0x10
    fn_Node* next;      // +0x14
};

// INFERRED: table layout from [this+8] buckets, [this+0xc] bucket count
struct fn_Table {
    int pad0[2];
    fn_Node** buckets;  // +8
    unsigned numBuckets; // +0xc
};

extern "C" unsigned __fastcall fn_005183a0(const fn_Vec3* self); // G3D::Vector3::hashCode

extern "C" int* __fastcall fn_004e5d30(fn_Table* self, int unusedEdx, const fn_Vec3* key)
{
    unsigned h = fn_005183a0(key);
    fn_Node* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h && key->x == n->key.x && key->y == n->key.y && key->z == n->key.z)
            break;
        n = n->next;
    }
    // INFERRED: original returns &n->value unconditionally (lea eax,[edx+0x10])
    return &n->value;
}
