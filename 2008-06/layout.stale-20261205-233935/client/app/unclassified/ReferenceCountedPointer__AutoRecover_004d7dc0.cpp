// =============================================================================
// ReferenceCountedPointer__AutoRecover_004d7dc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ReferenceCountedPointer__AutoRecover_004d7dc0.cpp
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

// INFERRED: this is a G3D::Table-style clear(): a bucket array of singly linked nodes is walked,

namespace G3D
{
class System {
public:
    static void free(void* p);
    static void alignedFree(void* p);
};
}

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

struct TableElem {
    int v;
    // INFERRED: element destructor lives at 0x502a70
    ~TableElem() { fn_00502a70(this, 0); }
};

struct TableNode {
    int hash;               // INFERRED: 0x00
    int pad[3];             // INFERRED: 0x04..0x0f
    TableElem elems[4];     // 0x10..0x1f
    TableNode* next;        // 0x20
};

struct TableObj {
    int unk0;
    int numEntries;         // +4
    TableNode** buckets;    // +8
    int numBuckets;         // +0xc
};

extern "C" void __fastcall fn_004d7dc0(TableObj* self, int unusedEdx)
{
    for (int i = 0; i < self->numBuckets; ++i) {
        TableNode* n = self->buckets[i];
        while (n) {
            TableNode* next = n->next;
            n->~TableNode();
            G3D::System::free(n);
            n = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->numBuckets = 0;
    self->numEntries = 0;
}
