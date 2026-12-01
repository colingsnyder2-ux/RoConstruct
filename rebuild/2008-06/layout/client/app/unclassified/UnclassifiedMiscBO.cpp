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

// INFERRED: the disassembly pushes no stack arguments, so the helper is declared
// with no extra arguments, which differs from the inferred 2-arg signature. It is
// probably the default constructor of a Vector2<float> member.
extern "C" int __fastcall fn_005445d0(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
        // INFERRED: member layout (point plus index); only the first member is initialised by the helper.
        Real m_afTuple[2];
        int m_iIndex;
    };
};

template <class Real>
ConvexHull2<Real>::SortedVertex::SortedVertex()
{
    fn_005445d0(this, 0);
}

template ConvexHull2<float>::SortedVertex::SortedVertex();

} // namespace Wml

// INFERRED: all types are opaque; layout of locals guessed from the frame offsets.
extern "C" {
void __fastcall fn_005410b0(void* self, int unusedEdx);
void __fastcall fn_0053f200(void* self, int unusedEdx, int key);
int __fastcall fn_005409e0(void* self, int unusedEdx, void* out, void* key);
int __fastcall fn_005409b0(void* self, int unusedEdx, void* a1);
int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_00540390(void* self, int unusedEdx);
void __fastcall fn_00540e60(void* self, int unusedEdx, int src);
int __fastcall fn_00540830(void* self, int unusedEdx, void* key, void* val);
int __fastcall fn_00540e40(void* self, int unusedEdx, int a1);
int __fastcall fn_00540370(void* self, int unusedEdx);
int __fastcall fn_00540e80(void* self, int unusedEdx);
int __fastcall fn_00540e90(void* self, int unusedEdx);
void __fastcall fn_00540e20(void* self, int unusedEdx);
int __fastcall fn_0053f720(void* self, int unusedEdx, int a1);

int __fastcall fn_0053f340(char* self, int unusedEdx, int arg)
{
    int set10[3];
    int it18[3];
    int end2c[3];
    int key24[5];

    fn_005410b0(set10, 0);
    fn_0053f200(key24, 0, arg);
    fn_005409e0(self + 8, 0, it18, key24);
    int endIt = fn_005409b0(self + 8, 0, end2c);
    if ((unsigned char)fn_00540ed0(it18, 0, endIt)) {
        int mem = fn_006a0920(0x24);
        int made = mem ? fn_00540390((void*)mem, 0) : 0;
        fn_00540e60(set10, 0, made);
        int slot = fn_00540830(self + 8, 0, key24, set10);
        fn_00540e40((void*)slot, 0, 0);
    } else {
        int p = fn_00540e90(it18, 0);
        fn_00540e40(set10, 0, p + 0xc);
    }
    fn_00540370(key24, 0);
    int q = fn_00540e80(set10, 0);
    int r = fn_0053f720((void*)q, 0, arg);
    fn_00540e20(set10, 0);
    return r;
}
}

// INFERRED: no class header was available. The layout is a guess from the disassembly:
// two bytes, a float at +4, and a G3D::ReferenceCountedPointer<Texture> at +8.
struct TexturePtrOpaque {
    void* ptr;
};

struct TextureSlot {
    char  b0;
    char  b1;
    float f;
    TexturePtrOpaque tex;
};

// ??0?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@QAE@ABV01@@Z
extern "C" void __fastcall fn_004f0820(TexturePtrOpaque* self, int unusedEdx, const TexturePtrOpaque* other);

// INFERRED: this is a copy constructor of an unnamed class, so it takes the
// source object by pointer and returns the destination.
extern "C" TextureSlot* __fastcall fn_005429e0(TextureSlot* self, int unusedEdx, const TextureSlot* other)
{
    self->b0 = other->b0;
    self->b1 = other->b1;
    self->f  = other->f;
    fn_004f0820(&self->tex, 0, &other->tex);
    return self;
}

#include <string>
#include <stdexcept>

// INFERRED: this is std::_Tree<set<int>>::_Insert(bool addleft, _Nodeptr where, const int& val),
// returning an iterator through a hidden return pointer.
struct TreeNode;
struct TreeImpl {
    char pad[0x18];
    TreeNode* head;   // +0x18
    unsigned size;    // +0x1c
};

extern "C" int __fastcall fn_00544760(void* self, int unusedEdx);                  // max_size()
extern "C" TreeNode* __fastcall fn_005453e0(void* self, int unusedEdx, TreeNode* a1, TreeNode* a2, TreeNode* a3, int a4, int a5); // _Buynode
extern "C" TreeNode** __fastcall fn_005423f0(void* self, int unusedEdx);           // _Root
extern "C" TreeNode** __fastcall fn_005508e0(void* self, int unusedEdx);           // _Lmost
extern "C" TreeNode** __fastcall fn_0054cec0(void* self, int unusedEdx);           // _Rmost
extern "C" TreeNode** fn_0054c630(TreeNode* n);                                    // _Left
extern "C" TreeNode** fn_0054c640(TreeNode* n);                                    // _Parent
extern "C" TreeNode** fn_00541da0(TreeNode* n);                                    // _Right
extern "C" char* fn_00544720(TreeNode* n);                                         // _Color
extern "C" void __fastcall fn_00544fc0(void* self, int unusedEdx, TreeNode* n);    // _Lrotate
extern "C" void __fastcall fn_00545130(void* self, int unusedEdx, TreeNode* n);    // _Rrotate
extern "C" void __fastcall fn_0054e320(void* self, int unusedEdx, TreeNode* node, void* tree); // iterator ctor

extern "C" void* __fastcall fn_00543100(TreeImpl* self, int unusedEdx, void* ret, bool addLeft, TreeNode* where, int val)
{
    if ((unsigned)(fn_00544760(self, 0) - 1) <= self->size) {
        // INFERRED: original builds a std::string and a length_error through fn_00402480
        throw std::length_error("map/set<T> too long");
    }

    TreeNode* newnode = fn_005453e0(self, 0, self->head, where, self->head, val, 0);
    ++self->size;

    if (where == self->head) {
        *fn_005423f0(self, 0) = newnode;
        *fn_005508e0(self, 0) = newnode;
        *fn_0054cec0(self, 0) = newnode;
    } else if (addLeft) {
        *fn_0054c630(where) = newnode;
        if (where == *fn_005508e0(self, 0))
            *fn_005508e0(self, 0) = newnode;
    } else {
        *fn_00541da0(where) = newnode;
        if (where == *fn_0054cec0(self, 0))
            *fn_0054cec0(self, 0) = newnode;
    }

    TreeNode* p = newnode;
    while (*fn_00544720(*fn_0054c640(p)) == 0) {
        if (*fn_0054c640(p) == *fn_0054c630(*fn_0054c640(*fn_0054c640(p)))) {
            TreeNode* y = *fn_00541da0(*fn_0054c640(*fn_0054c640(p)));
            if (*fn_00544720(y) == 0) {
                *fn_00544720(*fn_0054c640(p)) = 1;
                *fn_00544720(y) = 1;
                *fn_00544720(*fn_0054c640(*fn_0054c640(p))) = 0;
                p = *fn_0054c640(*fn_0054c640(p));
            } else {
                if (p == *fn_00541da0(*fn_0054c640(p))) {
                    p = *fn_0054c640(p);
                    fn_00544fc0(self, 0, p);
                }
                *fn_00544720(*fn_0054c640(p)) = 1;
                *fn_00544720(*fn_0054c640(*fn_0054c640(p))) = 0;
                fn_00545130(self, 0, *fn_0054c640(*fn_0054c640(p)));
            }
        } else {
            TreeNode* y = *fn_0054c630(*fn_0054c640(*fn_0054c640(p)));
            if (*fn_00544720(y) == 0) {
                *fn_00544720(*fn_0054c640(p)) = 1;
                *fn_00544720(y) = 1;
                *fn_00544720(*fn_0054c640(*fn_0054c640(p))) = 0;
                p = *fn_0054c640(*fn_0054c640(p));
            } else {
                if (p == *fn_0054c630(*fn_0054c640(p))) {
                    p = *fn_0054c640(p);
                    fn_00545130(self, 0, p);
                }
                *fn_00544720(*fn_0054c640(p)) = 1;
                *fn_00544720(*fn_0054c640(*fn_0054c640(p))) = 0;
                fn_00544fc0(self, 0, *fn_0054c640(*fn_0054c640(p)));
            }
        }
    }

    *fn_00544720(*fn_005423f0(self, 0)) = 1;
    fn_0054e320(ret, 0, newnode, self);
    return ret;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with none, despite the "2 stack args" hint.
extern "C" int __fastcall fn_00550de0(void* self, int unusedEdx);

// INFERRED: the class is unknown, so the object is treated as an opaque struct.
struct Unknown543650;

extern "C" int __fastcall fn_00543650(Unknown543650* self, int unusedEdx)
{
    // INFERRED: forwards the sub-object at this+0x14 and returns the callee's eax.
    return fn_00550de0(reinterpret_cast<char*>(self) + 0x14, unusedEdx);
}
