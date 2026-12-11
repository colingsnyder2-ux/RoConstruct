// =============================================================================
// AutoRecover_004e6050.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e6050.cpp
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

#include <windows.h>
#include <new>

// INFERRED: layout from disassembly; intrusive refcounted body with node list at +8.
struct NodeItem {
    virtual void slot0();
    virtual void slot1();
};
struct Node {
    NodeItem* data;
    Node* next;
};
struct Body {
    virtual ~Body();
    volatile LONG refs;
    Node* head;
};
struct BodyRef4 {
    Body* p[4];
};

extern "C" BodyRef4* __fastcall fn_004e6050(BodyRef4* self, int unusedEdx, BodyRef4* src)
{
    for (int i = 0; i < 4; ++i) {
        Body* n = src->p[i];
        if (n == self->p[i])
            continue;
        if (self->p[i]) {
            if (InterlockedDecrement(&self->p[i]->refs) == 0) {
                Node* node = self->p[i]->head;
                while (node) {
                    node->data->slot1();
                    Node* cur = node;
                    node = node->next;
                    ::operator delete(cur);
                }
                if (self->p[i])
                    delete self->p[i];
            }
            self->p[i] = 0;
        }
        if (n) {
            self->p[i] = n;
            InterlockedIncrement(&n->refs);
        }
    }
    return self;
}
