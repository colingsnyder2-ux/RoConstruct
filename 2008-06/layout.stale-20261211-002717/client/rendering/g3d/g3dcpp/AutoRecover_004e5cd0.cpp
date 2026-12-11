// =============================================================================
// AutoRecover_004e5cd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004e5cd0.cpp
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

// INFERRED: local layouts from disassembly; no native header found.
struct Vec3 { float x, y, z; };

struct Vec3Node {
    unsigned int hash;   // +0
    Vec3 key;            // +4
    unsigned int pad;    // +0x10 INFERRED: unused by this function
    Vec3Node* next;      // +0x14
};

struct Vec3Table {
    unsigned int pad0;       // +0
    unsigned int pad1;       // +4
    Vec3Node** buckets;      // +8
    unsigned int bucketCount; // +0xc
};

extern "C" unsigned int __fastcall fn_005183a0(const Vec3* self); // G3D::Vector3::hashCode

extern "C" bool __fastcall fn_004e5cd0(Vec3Table* self, int unusedEdx, const Vec3* v)
{
    unsigned int h = fn_005183a0(v);
    Vec3Node* n = self->buckets[h % self->bucketCount];
    for (; n; n = n->next) {
        if (n->hash == h && v->x == n->key.x && v->y == n->key.y && v->z == n->key.z)
            return true;
    }
    return false;
}
