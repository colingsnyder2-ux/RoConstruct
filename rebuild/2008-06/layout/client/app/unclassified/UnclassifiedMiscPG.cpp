// =============================================================================
// AutoRecover_004d8e30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d8e30.cpp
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

extern "C" char g_00826bfc[];   // INFERRED: unnamed global at 0x00826bfc in the original
#include "G3D/System.h"

// INFERRED: the disassembly pushes no stack args and does not set edx before this call, so only ecx is passed.
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: file-local layout types; offsets taken from the disassembly
struct Local_004d8e30_Node {
    unsigned char data[8];
    void* vtable;            // +8
    unsigned char payload[12];
    Local_004d8e30_Node* next; // +0x18
};

struct Local_004d8e30 {
    unsigned int field0;
    int size;                // +4
    Local_004d8e30_Node** buckets; // +8
    int bucketCount;         // +0xc
};

extern "C" void __fastcall fn_004d8e30(Local_004d8e30* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8e30_Node* node = self->buckets[i];
        while (node) {
            Local_004d8e30_Node* next = node->next;
            node->vtable = (void*)((int)&g_00826bfc);
            fn_004d7e30(&node->vtable);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->bucketCount = 0;
    self->size = 0;
}
