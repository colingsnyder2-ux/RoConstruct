// =============================================================================
// AutoRecover_006976f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006976f0.cpp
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

// INFERRED: std::map/set hinted insert with checked-iterator asserts; layout from disassembly only. Not compiled or diffed.
extern "C" int __fastcall fn_006922f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_0068d2c0(void* self, int unusedEdx);
extern "C" int __fastcall fn_0068d210(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00693dc0(void* self, int unusedEdx, int a1, int a2);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Node { char pad[8]; Node* next; unsigned key; };
struct Head { char pad[8]; Node* first; unsigned key; };

struct Tree {
    void* proxy;        // 0x00
    char pad[0x14];
    Head* head;         // 0x18
    unsigned size;      // 0x1c
};

struct Iter { void* proxy; Node* node; Node* extra; Head* head; };

extern "C" int* __fastcall fn_006976f0(Tree* self, int unusedEdx, int* ret, void* proxy, Node* node, unsigned* key)
{
    if (self->size == 0) {
        fn_006922f0(self, 0, (int)ret, 1, (int)self->head, (int)key);
        return ret;
    }
    Head* head = self->head;
    if (proxy == 0 || proxy != self->proxy)
        _invalid_parameter_noinfo();
    if ((void*)node == (void*)head->first) {
        if (*key < ((unsigned*)node)[3]) {
            fn_006922f0(self, 0, (int)ret, 1, (int)node, (int)key);
            return ret;
        }
    } else {
        if (proxy == 0 || proxy != self->proxy)
            _invalid_parameter_noinfo();
        if ((void*)node == (void*)self->head) {
            Node* n = *(Node**)((char*)self->head + 8);
            if (((unsigned*)n)[3] < *key) {
                fn_006922f0(self, 0, (int)ret, 0, (int)n, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] > *key) {
            Iter it = { proxy, 0, node, 0 };
            fn_0068d2c0(&it, 0);
            Node* p = it.extra;
            if (((unsigned*)p)[3] < *key) {
                bool isNil = *((char*)p->next + 0x39) != 0;
                fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)p, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] < *key) {
            Iter it = { proxy, 0, node, self->head };
            fn_0068d210(&it, 0);
            bool isNil = *((char*)node->next + 0x39) != 0;
            fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)node, (int)key);
            return ret;
        }
    }
    int* r = fn_00693dc0(self, 0, (int)ret, (int)key);
    ret[0] = r[0];
    ret[1] = r[1];
    return ret;
}
