// =============================================================================
// AutoRecover_00542820.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00542820.cpp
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

extern "C" int __fastcall fn_00540f70(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005407e0(void* self, int unusedEdx);
// ReferenceCountedPointer<...>::zeroPointer
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

// INFERRED: layout of the owner object and its singly linked list of back-pointers
struct ListObj;
struct ListNode {
    ListObj* value;
    ListNode* next;
};
struct ListParent {
    int pad0;
    int pad1;
    ListNode* head; // at +8
};
struct ListObj {
    int pad0;
    ListParent* parent; // at +4
};

// INFERRED: 4-byte smart pointer temporary whose destructor calls zeroPointer
struct TempPtr {
    void* p;
    ~TempPtr() { fn_00502a70(this, 0); }
};

extern "C" void __fastcall fn_00542820(ListObj* self, int unusedEdx)
{
    TempPtr tmp;
    fn_00540f70(self, 0, (int)&tmp);
    if ((unsigned char)fn_005407e0(&tmp, 0)) {
        ListNode** pp = &self->parent->head;
        while ((*pp)->value != self) {
            pp = &(*pp)->next;
        }
        ListNode* node = *pp;
        *pp = node->next;
        operator delete(node);
    }
    self->parent = 0;
}
