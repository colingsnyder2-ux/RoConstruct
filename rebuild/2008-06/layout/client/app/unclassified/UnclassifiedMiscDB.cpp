#include <intrin.h>

// INFERRED: layouts reconstructed from the disassembly only; no headers were provided.
struct SpCounted {
    virtual void dispose();
    virtual void destroy();
    long use;
    long weak;
};

struct SharedCount {
    SpCounted* pi;
};

struct SlotImpl {
    char pad[0x1c];
    struct SlotData* data;
};

struct SlotData {
    int unk0;
    int unk4;
    int unk8; // non-zero when the slot is still valid
};

struct Slot {
    SlotImpl* impl; // [0]
    int unk4;
    char function[1]; // +8: the boost::function held by the slot
};

struct Connection {
    int unk0;
    void* weakPtr; // +4
    void* weakCnt; // +8
    bool blocked;  // +0xc
};

struct AnyHolder {
    virtual void destroyDeleting(int flags);
};

struct SignalOwner {
    void* impl; // [0]
};

// Callees (INFERRED conventions; see notes)
// INFERRED: 0x6a0920 is called as "push 4 ... add esp,4", i.e. cdecl operator new(4).
extern "C" void* fn_006a0920(unsigned size);
extern "C" void __fastcall fn_0042a800(SharedCount* self, int unusedEdx, int* p);
extern "C" void fn_0047d410(SharedCount* sp, int* p, int* q);
extern "C" void __fastcall fn_004b1aa0(void* self, int unusedEdx, const void* fn);
extern "C" void __fastcall fn_004915b0(Slot* self, int unusedEdx, void* sretSharedPtr);
extern "C" Connection* __fastcall fn_0056a900(void* self, int unusedEdx, Connection* ret, void* slotData, void* any, void* group);

extern "C" Connection* __fastcall fn_004e8e70(SignalOwner* self, int unusedEdx,
                                              Connection* ret, int* value,
                                              Slot* slot, int unusedArg4)
{
    SlotData* sd = slot->impl->data;
    if (sd == 0 || sd->unk8 == 0) {
        ret->weakPtr = 0;
        ret->weakCnt = 0;
        ret->blocked = false;
        return ret;
    }

    int* p = (int*)fn_006a0920(4);
    if (p)
        *p = *value;

    SharedCount sc;
    fn_0042a800(&sc, 0, p);
    SharedCount tmp;
    fn_0047d410(&tmp, p, p);

    struct { void* a; void* b; } anyStore;
    fn_004b1aa0(&anyStore, 0, slot->function);

    struct { void* p; void* c; } dataPtr;
    fn_004915b0(slot, 0, &dataPtr);

    char group[8];
    Connection* r = fn_0056a900(self->impl, 0, ret, dataPtr.p, &anyStore, group);

    AnyHolder* h = (AnyHolder*)anyStore.a;
    if (h)
        h->destroyDeleting(1);

    SpCounted* pi = sc.pi;
    if (pi) {
        if (_InterlockedDecrement(&pi->use) == 0) {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak) == 0)
                pi->destroy();
        }
    }
    return r;
}

extern "C" char g_00826c0c[];   // INFERRED: unnamed global at 0x00826c0c in the original
#include "G3D/System.h"

// INFERRED: the original sets ecx only and pushes nothing, so the callee is declared
// with the object pointer alone. A dummy edx argument would add an extra "xor edx, edx".
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: file-local types; layout from disassembly offsets
struct Local_004d8f10Payload {
    void* vtable;
    unsigned char data[12];
};

struct Local_004d8f10Node {
    unsigned char data[8];
    Local_004d8f10Payload value;
    Local_004d8f10Node* next;
};

struct Local_004d8f10Table {
    unsigned int field0;
    int size;
    Local_004d8f10Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8f10(Local_004d8f10Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8f10Node* node = self->buckets[i];
        while (node) {
            Local_004d8f10Node* next = node->next;
            // INFERRED: vtable pointer constant ((int)&g_00826c0c) from the original
            node->value.vtable = (void*)((int)&g_00826c0c);
            fn_004d7e30(&node->value);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->bucketCount = 0;
    self->size = 0;
}

extern "C" int __fastcall fn_004e7810(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e87c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7dc0(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508530(unsigned n);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int n);

// INFERRED: vtable of G3D Array<int>; unknown global, address-taken
extern "C" char g_00826bf4[];

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; 16-byte Array<int> value copied via fn_004e7810
struct Arr {
    void* vt;
    int d[3];
    Arr(const Arr& o) {
        vt = (void*)g_00826bf4;
        fn_004e7810(this, 0, (int)&o);
    }
};

struct Node {
    unsigned hash;
    unsigned key;
    Arr value;
    Node* next;
};

struct Tbl {
    int pad;
    int size;
    Node** bucket;
    unsigned numBuckets;
    void set(const unsigned* key, const Arr& value);
};

extern "C" void __fastcall fn_004e9070(Tbl* self, int unusedEdx, const unsigned* key, const Arr* value) {
    self->set(key, *value);
}

void Tbl::set(const unsigned* key, const Arr& value) {
    unsigned h = *key;
    unsigned b = h % numBuckets;
    Node* n = bucket[b];
    if (!n) {
        Node* m = (Node*)fn_00508530(0x1c);
        Node* r = 0;
        if (m) {
            Arr tmp(value);
            r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, 0);
        }
        bucket[b] = r;
        ++size;
        return;
    }
    int count = 1;
    bool conflict = true;
    while (n) {
        conflict = conflict && n->hash == h;
        if (h == n->hash && n->key == h) {
            Arr* v = &n->value;
            if (v != &value) {
                fn_004d7dc0(v, 0);
                fn_004e7810(v, 0, (int)&value);
            }
            return;
        }
        n = n->next;
        ++count;
    }
    if (!conflict && count > 5 && numBuckets < (unsigned)(size * 4)) {
        fn_004e5e10(this, 0, numBuckets * 2 + 1);
    }
    b = h % numBuckets;
    Node* m = (Node*)fn_00508530(0x1c);
    Node* r = 0;
    if (m) {
        Arr tmp(value);
        r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, (int)bucket[b]);
    }
    bucket[b] = r;
    ++size;
}

// INFERRED: std::map<K,V>::insert(hint, value) in debug-iterator form (_HAS_ITERATOR_DEBUGGING-style
// proxy check). Layout from the disassembly: +0 proxy, +8 comparator, +0x18 head node, +0x1c size.
// _invalid_parameter_noinfo checks are omitted; the debug-iterator proxy checks are not reproduced.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    int key[1];          // key lives at +0xc
    char pad[0x29 - 0x10];
    char isnil;          // +0x29
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeMap {
    void* proxy;
    int unused4;
    char cmp[0x10];      // comparator at +8
    TreeNode* head;      // +0x18
    int size;            // +0x1c
};

extern "C" int __fastcall fn_004e7cd0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_004e61a0(void* self, int unusedEdx, int a1, int a2);
extern "C" TreeIter* __fastcall fn_004e8d50(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004386e0(TreeIter* it);   // _Dec
extern "C" void __fastcall fn_00438770(TreeIter* it);   // _Inc
extern "C" bool __fastcall fn_005ecca0(TreeIter* a, int unusedEdx, TreeIter* b);   // operator==

extern "C" TreeIter* __fastcall fn_004e9a30(TreeMap* self, int unusedEdx,
                                            TreeIter* out, void* hintProxy,
                                            TreeNode* hintNode, int key)
{
    void* cmp = self->cmp;
    TreeNode* head = self->head;

    if (self->size == 0) {
        fn_004e7cd0(self, 0, (int)out, 1, (int)head, key);
        return out;
    }

    if (hintNode == head->left) {
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
            return out;
        }
    } else if (hintNode == head) {
        TreeNode* last = head->right;
        if (fn_004e61a0(cmp, 0, (int)&last->key[0], key)) {
            fn_004e7cd0(self, 0, (int)out, 0, (int)last, key);
            return out;
        }
    } else {
        TreeIter it;
        it.proxy = hintProxy;
        it.node = hintNode;
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004386e0(&it);
            TreeNode* prev = it.node;
            if (fn_004e61a0(cmp, 0, (int)&prev->key[0], key)) {
                if (prev->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)prev, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
                return out;
            }
        }
        if (fn_004e61a0(cmp, 0, (int)&hintNode->key[0], key)) {
            TreeIter end;
            end.proxy = self->proxy;
            end.node = self->head;
            it.proxy = hintProxy;
            it.node = hintNode;
            fn_00438770(&it);
            TreeNode* next = it.node;
            if (fn_005ecca0(&it, 0, &end) ||
                fn_004e61a0(cmp, 0, key, (int)&next->key[0])) {
                if (hintNode->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)hintNode, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)next, key);
                return out;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8d50(self, 0, (int)&tmp, key);
    out->proxy = r->proxy;
    out->node = r->node;
    return out;
}
