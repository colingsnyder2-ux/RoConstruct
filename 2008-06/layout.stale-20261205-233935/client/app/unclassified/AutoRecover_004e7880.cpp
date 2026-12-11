// =============================================================================
// AutoRecover_004e7880.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7880.cpp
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

// INFERRED: copy-constructor-like routine for a hash-table style container:
// INFERRED: fn_004e6f50 clones a node chain, returns new head. The target never

extern "C" int __fastcall fn_004e6f50(void* self);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);

struct HashTable {
    int pad0;
    int count;
    void** buckets;
    int numBuckets;
};

extern "C" void __fastcall fn_004e7880(HashTable* self, int unusedEdx, HashTable* other)
{
    self->count = other->count;
    self->numBuckets = other->numBuckets;
    // INFERRED: G3D::System::alignedMalloc(size, alignment) and System::memset
    self->buckets = (void**)fn_00508580(self->numBuckets * 4, 16);
    fn_00508a30(self->buckets, 0, self->numBuckets * 4);
    for (int i = 0; i < self->numBuckets; ++i) {
        if (other->buckets[i]) {
            self->buckets[i] = (void*)fn_004e6f50(other->buckets[i]);
        }
    }
}
