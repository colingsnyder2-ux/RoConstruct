// =============================================================================
// AutoRecover_004e60f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e60f0.cpp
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

// INFERRED: layouts reconstructed from the disassembly; real class names are unknown.
struct Item {
    virtual ~Item();
    virtual void onRelease();   // vtable slot 1, called with no args
};

struct Node {
    Item* item;   // +0
    Node* next;   // +4
};

struct Counted {
    virtual ~Counted();         // slot 0, called with flag 1 (scalar deleting dtor)
    volatile LONG refs;         // +4
    Node* head;                 // +8
};

struct Handle {
    Counted* p;
};

// INFERRED: this is an intrusive shared-pointer assignment operator
extern "C" Handle* __fastcall fn_004e60f0(Handle* self, int unusedEdx, Handle* other)
{
    Counted* nb = other->p;
    if (nb == self->p)
        return self;

    if (self->p) {
        if (InterlockedDecrement(&self->p->refs) == 0) {
            Node* n = self->p->head;
            while (n) {
                n->item->onRelease();
                Node* cur = n;
                n = n->next;
                delete cur;
            }
            if (self->p)
                delete self->p;
        }
        self->p = 0;
    }
    if (nb) {
        self->p = nb;
        InterlockedIncrement(&nb->refs);
    }
    return self;
}
