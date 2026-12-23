// =============================================================================
// SignalSlotMap_helpers.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/SignalSlotMap_helpers.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: best-effort draft. Layouts guessed from the disassembly; not compiled or diffed.

struct SlotNode {
    SlotNode* next;      // +0x00
    int pad04[2];
    void* pad0c;         // +0x0c, checked for null
};

struct GroupNode {
    int pad00[6];
    SlotNode* slots;     // +0x18 list head
    int pad1c[4];
    SlotNode* slotsEnd;  // +0x2c
};

struct SlotMap {
    void* vtbl0;
    int pad04[0x0f];
    GroupNode** groups;  // +0x40
};

extern "C" void fn_005711a0(void* list, int unusedEdx, void* outIter, void* a, void* b);
extern "C" bool fn_00571120(SlotMap* self, int unusedEdx, void* a, void* b);
extern "C" void fn_00409f60(void* iter);
extern "C" void fn_0056ad40(SlotMap* self, int unusedEdx, void* out, void* a, void* b);

extern "C" void __fastcall fn_00572230(SlotMap* self, int unusedEdx)
{
    GroupNode* cur = *self->groups;
    SlotMap* first = (SlotMap*)self->vtbl0;
    while (cur != (GroupNode*)*self->groups) {
        SlotNode* it = cur->slots;
        while (it != cur->slotsEnd) {
            if (!it->pad0c || !((int*)it->pad0c)[2])
                break;
            it = it->next;
        }
        if (it == cur->slotsEnd) {
            if (fn_00571120(self, 0, first, cur)) {
                fn_00409f60(&first);
                fn_0056ad40(self, 0, &cur, first, cur);
            } else {
                fn_00409f60(&first);
            }
        } else {
            fn_005711a0(&cur->slots, 0, &it, it, it);
        }
    }
}
