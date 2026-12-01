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

#include <stddef.h>

namespace G3D {
class System {
public:
    static void* malloc(size_t n);
};
}

// INFERRED: 16-byte value with a vptr, copy-constructed by fn_004e7880 and destroyed by fn_004d7e30.
struct TblValue;
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);

struct TblValue {
    int d[3];
    virtual void anchor() {}
    TblValue(const TblValue& o) { fn_004e7880(this, 0, (int)&o); }
};

// INFERRED: hash node of G3D::Table: hash, key, value, next (0x1c bytes)
struct TblNode {
    unsigned hashCode;
    unsigned key;
    TblValue value;
    TblNode* next;
};

// INFERRED: G3D::Table layout
struct TblTable {
    int pad0;
    int _size;
    TblNode** bucket;
    unsigned numBuckets;
};

// node constructor: (key, value by value, hash, next)
extern "C" int __fastcall fn_004e8880(void* self, int unusedEdx, unsigned key, TblValue value, unsigned hash, TblNode* next);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);

extern "C" void __fastcall fn_004e9210(TblTable* self, int unusedEdx, const unsigned* key, const TblValue* value)
{
    unsigned code = *key;
    unsigned b = code % self->numBuckets;
    TblNode* node = self->bucket[b];

    if (node == 0) {
        TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
        if (n) {
            fn_004e8880(n, 0, *key, *value, code, (TblNode*)0);
            self->bucket[b] = n;
        } else {
            self->bucket[b] = 0;
        }
        ++self->_size;
        return;
    }

    int len = 1;
    bool allSame = true;
    do {
        allSame = allSame && (code == node->hashCode);
        if (code == node->hashCode && node->key == code) {
            if (&node->value != value) {
                fn_004d7e30(&node->value, 0);
                fn_004e7880(&node->value, 0, (int)value);
            }
            return;
        }
        node = node->next;
        ++len;
    } while (node);

    if (!allSame && len > 5 && (int)self->numBuckets < self->_size * 20) {
        fn_004e5e10(self, 0, (int)(self->numBuckets * 2 + 1));
    }

    b = code % self->numBuckets;
    TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
    if (n) {
        fn_004e8880(n, 0, *key, *value, code, self->bucket[b]);
        self->bucket[b] = n;
    } else {
        self->bucket[b] = 0;
    }
    ++self->_size;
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

extern "C" char g_00826ea8[];   // INFERRED: unnamed global at 0x00826ea8 in the original

// INFERRED: object layout is a vptr at +0 and a two-dword payload at +8.
struct Local_004e9e80 {
    int dummy;
};

// INFERRED: callee is RBX::StringConverter<G3D::CoordinateFrame>::convertToValue; its real signature is unknown, so it is declared as taking one pointer.
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004e9e80* __fastcall fn_004e9e80(Local_004e9e80* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826ea8);
        return self;
    }
    *(int*)self = 0;
    return self;
}
