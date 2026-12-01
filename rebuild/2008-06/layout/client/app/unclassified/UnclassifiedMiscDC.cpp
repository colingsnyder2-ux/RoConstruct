// INFERRED: the CRT header in this toolchain does not declare this, so declare the MSVCR90 import here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from raw offsets in the disassembly.
struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    int data[5];       // +0xc .. +0x1f (key/value storage)
    char color;        // +0x20
    char isnil;        // +0x21
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeObj {
    void* proxy;       // +0
    int pad4;          // +4
    int comp;          // +8 (comparator, address passed as 'this')
    int pad0c[3];      // +0xc
    TreeNode* head;    // +0x18
    unsigned size;     // +0x1c
};

extern "C" int __fastcall fn_004e7ad0(void* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const int* val);
extern "C" int __fastcall fn_004e6170(void* self, int unusedEdx, const void* a1, const void* a2);
extern "C" TreeIter* __fastcall fn_004e8c40(void* self, int unusedEdx, TreeIter* out, const int* val);
extern "C" void __fastcall fn_004e6270(TreeIter* it);   // const_iterator::_Dec
extern "C" void __fastcall fn_004d7240(TreeIter* it);   // const_iterator::_Inc
extern "C" char __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other); // iterator ==

extern "C" TreeIter* __fastcall fn_004e9c50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* hintProxy, TreeNode* hintNode, const int* val)
{
    TreeObj* t = self;
    if (t->size == 0) {
        fn_004e7ad0(t, 0, ret, 1, t->head, val);
        return ret;
    }

    TreeNode* begin = t->head->left;
    if (!hintProxy || hintProxy != t->proxy)
        _invalid_parameter_noinfo();

    if (hintNode == begin) {
        int a = val[3];
        int b = hintNode->data[3];
        bool less;
        if (a < b)
            less = true;
        else if (a > b)
            less = false;
        else
            less = (const void*)val < (const void*)&hintNode->data[0];
        if (less) {
            fn_004e7ad0(t, 0, ret, 1, hintNode, val);
            return ret;
        }
    } else {
        TreeNode* head = t->head;
        if (!hintProxy || hintProxy != t->proxy)
            _invalid_parameter_noinfo();

        if (hintNode == head) {
            TreeNode* last = t->head->right;
            if (fn_004e6170(&t->comp, 0, &last->data[0], val) & 0xff) {
                fn_004e7ad0(t, 0, ret, 0, last, val);
                return ret;
            }
        } else {
            bool tryNext = true;
            if (fn_004e6170(&t->comp, 0, val, &hintNode->data[0]) & 0xff) {
                TreeIter it;
                it.proxy = hintProxy;
                it.node = hintNode;
                fn_004e6270(&it);
                TreeNode* prev = it.node;
                if (fn_004e6170(&t->comp, 0, &prev->data[0], val) & 0xff) {
                    if (prev->right->isnil)
                        fn_004e7ad0(t, 0, ret, 0, prev, val);
                    else
                        fn_004e7ad0(t, 0, ret, 1, hintNode, val);
                    return ret;
                }
                tryNext = true;
            }
            if (tryNext && (fn_004e6170(&t->comp, 0, &hintNode->data[0], val) & 0xff)) {
                TreeIter its[2];
                its[0].proxy = hintProxy;
                its[0].node = hintNode;
                its[1].proxy = t->proxy;
                its[1].node = t->head;
                fn_004d7240(&its[0]);
                char atEnd = fn_005ecca0(&its[0], 0, &its[1]);
                TreeNode* next = its[0].node;
                if (atEnd || (fn_004e6170(&t->comp, 0, val, &next->data[0]) & 0xff)) {
                    if (hintNode->right->isnil)
                        fn_004e7ad0(t, 0, ret, 0, hintNode, val);
                    else
                        fn_004e7ad0(t, 0, ret, 1, next, val);
                    return ret;
                }
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8c40(t, 0, &tmp, val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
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

extern "C" char g_00826c14[];   // INFERRED: unnamed global at 0x00826c14 in the original
#include "G3D/System.h"

// INFERRED: the callee takes only ecx (the disassembly sets up no edx and pushes no stack args).
// Declared with a single fastcall argument so the compiler does not zero edx before the call.
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: the node payload is a polymorphic object at offset 8 whose vtable is reset before destruction.
struct Local_004d8f80Node {
    unsigned char data[8];
    void* vtable;
    unsigned char payload[12];
    Local_004d8f80Node* next;
};

// INFERRED: hash table container with buckets at +8 and bucketCount at +0xc.
struct Local_004d8f80Table {
    unsigned int field0;
    int size;
    Local_004d8f80Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8f80(Local_004d8f80Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8f80Node* node = self->buckets[i];
        while (node) {
            Local_004d8f80Node* next = node->next;
            node->vtable = (void*)((int)&g_00826c14);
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

extern "C" char g_00826eb0[];   // INFERRED: unnamed global at 0x00826eb0 in the original
#include <string>

// INFERRED: the callee takes the std::string by const reference plus the output
// pointer; the disassembly pushes one stack arg (&local) with the string
// reference carried in the stack slot as the 3rd argument.
struct Local_004e9ee0 {
    int vtbl;
    int pad;
    int val[2];
};

extern "C" bool __cdecl fn_0060a2f0(int* out);

extern "C" Local_004e9ee0* __fastcall fn_004e9ee0(Local_004e9ee0* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    self->vtbl = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        self->vtbl = ((int)&g_00826eb0);
        return self;
    }
    self->vtbl = 0;
    return self;
}

struct S {
    int f(int a, int b, int c);
};

// StringConverter<CoordinateFrame>::convertToValue
extern "C" bool __cdecl fn_0060a2f0(int* p);

// INFERRED: the value stored at offset 0 is the address of an unknown global (likely a vtable)
extern "C" char g_00826eb8;

// INFERRED: unnamed target, so it is defined as the fixed-name extern "C" __fastcall function
extern "C" int __fastcall fn_004e9f40(S* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = (int)&g_00826eb8;
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

extern "C" char g_00826f64[];   // INFERRED: unnamed global at 0x00826f64 in the original
struct Local_004ea260 {
    int f(int a, int b, int c);
};

// INFERRED: convertToValue(const std::string&, CoordinateFrame&) analog; first stack arg is passed through a local 2-dword block
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" int __fastcall fn_004ea260(Local_004ea260* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826f64);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

extern "C" char g_00826f6c[];   // INFERRED: unnamed global at 0x00826f6c in the original
struct Local_004ea2c0 {
    int f(int a, int b, int c);
};

// INFERRED: callee takes a pointer to an 8-byte output and (by stack) the string reference pair
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004ea2c0* __fastcall fn_004ea2c0(Local_004ea2c0* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826f6c);
        return self;
    }
    *(int*)self = 0;
    return self;
}

extern "C" char g_00826f74[];   // INFERRED: unnamed global at 0x00826f74 in the original
// INFERRED: the convertToValue callee takes a pointer to a local 8-byte buffer (the first two args are stored there); its real signature is StringConverter<CoordinateFrame>::convertToValue(const std::string&, CoordinateFrame&), but only the stack layout matters here.
extern "C" bool __cdecl fn_0060a2f0(int* p);

struct Local_004ea320 {
    int f(int a, int b, int c);
};

extern "C" int __fastcall fn_004ea320(Local_004ea320* self, int unusedEdx, int a, int b, int c);

extern "C" int __fastcall fn_004ea320(Local_004ea320* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826f74);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

extern "C" char g_00826f7c[];   // INFERRED: unnamed global at 0x00826f7c in the original
// INFERRED: callee is StringConverter<CoordinateFrame>::convertToValue(const std::string&, CoordinateFrame&) per the mangled comment; the real signature is unknown here, so it is declared as an extern "C" fn_ taking the output pointer (the std::string argument is passed by the caller frame).
extern "C" bool __cdecl fn_0060a2f0(int* out);

// INFERRED: unnamed target, class unknown; declared as a fastcall member helper.
struct Local_004ea380 {
    int vtbl;
};

extern "C" Local_004ea380* __fastcall fn_004ea380(Local_004ea380* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826f7c);
        return self;
    }
    *(int*)self = 0;
    return self;
}
