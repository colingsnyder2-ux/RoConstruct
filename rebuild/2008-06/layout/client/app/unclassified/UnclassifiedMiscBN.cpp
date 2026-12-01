// INFERRED: no headers were available, so the layout is reconstructed from the
// disassembly. Each reference-counted object has a vtable at +0 and its atomic
// refcount at +4. The slot-0 virtual is the deleting destructor, called with 1.
struct RCObjectLocal {
    virtual int deletingDtor(int flags);
    int refCount; // G3D::AtomicInt32 at +4
};

struct RCPointerLocal {
    RCObjectLocal* m_p;
};

// G3D::AtomicInt32::decrement (thiscall)
extern "C" unsigned int __fastcall fn_0045ad80(int* atomic, int unusedEdx);
// G3D::ReferenceCountedObject::zeroWeakPointers (thiscall)
extern "C" void __fastcall fn_0045ad90(RCObjectLocal* obj, int unusedEdx);

extern "C" void __fastcall fn_00542580(RCPointerLocal* self, int unusedEdx)
{
    if (self->m_p != 0) {
        if (fn_0045ad80(&self->m_p->refCount, 0) == 0) {
            fn_0045ad90(self->m_p, 0);
            RCObjectLocal* obj = self->m_p;
            if (obj != 0) {
                obj->deletingDtor(1);
            }
        }
        self->m_p = 0;
    }
}

struct Obj542680;
extern "C" int __fastcall fn_005429e0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00544320(void* self, int unusedEdx, int a1);
// INFERRED: unwind state 0 after the first call means the base part is destroyed on exception.
// Real base dtor is unknown, so the unwind funclet will not match exactly.
extern "C" void __fastcall fn_unwind_542680(void* self);

struct BaseGuard542680 {
    void* p;
    ~BaseGuard542680() { fn_unwind_542680(p); }
};

extern "C" Obj542680* __fastcall fn_00542680(Obj542680* self, int unusedEdx, int a1, int a2)
{
    fn_005429e0(self, 0, a1);
    BaseGuard542680 g = { self };
    fn_00544320((char*)self + 0xc, 0, a2);
    g.p = 0;
    return self;
}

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

// INFERRED: this is std::vector<T>::_Insert_n(where, count, val) for a 4-byte,
// ref-counted element type. The vector layout is: allocator at +8, first at +0xc,
// last at +0x10, end at +0x14. The first stack arg is unused.

extern "C" int __fastcall fn_005462e0(void* self, int unusedEdx);   // capacity
extern "C" int __fastcall fn_00546320(void* self, int unusedEdx);   // size
extern "C" int __fastcall fn_00542a30(void* self, int unusedEdx);   // max_size
extern "C" int fn_00553270(void);                                   // _Xlen
extern "C" int __fastcall fn_00542de0(void* self, int unusedEdx, int a1); // allocate
extern "C" int __fastcall fn_00541540(void* self, int unusedEdx, int a1, int a2, int a3); // _Ufill
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);         // _Destroy
extern "C" int __fastcall fn_00545fa0(void* self, int unusedEdx, int first, int last, int dest); // _Umove
extern "C" void fn_00545fd0(int first, int last, const void* val);          // std::fill
extern "C" int fn_00546000(int first, int last, int dest);                  // move_backward
extern "C" void __fastcall fn_00543610(void* alloc, int unusedEdx, int ptr, int count); // deallocate
extern "C" void __fastcall fn_004f0820(void* self, int unusedEdx, const void* other);   // ref copy ctor
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);          // ref dtor

namespace {
struct RefElem {
    int p;
    RefElem(const RefElem& o) { fn_004f0820(this, 0, &o); }
    ~RefElem() { fn_00502a70(this, 0); }
};
}

extern "C" void __fastcall fn_00542a50(void* self, int unusedEdx, int unusedArg, int where, unsigned count, const RefElem* val)
{
    char* base = (char*)self;
    int*& pFirst = *(int**)(base + 0xc);
    int*& pLast  = *(int**)(base + 0x10);
    int*& pEnd   = *(int**)(base + 0x14);
    void* alloc  = base + 8;

    unsigned cap = (unsigned)fn_005462e0(self, 0);
    if (count == 0)
        return;

    if ((unsigned)fn_00542a30(self, 0) - (unsigned)fn_00546320(self, 0) < count) {
        fn_00553270();
        return;
    }

    if (cap < (unsigned)fn_00546320(self, 0) + count) {
        unsigned half = cap >> 1;
        if ((unsigned)fn_00542a30(self, 0) - half < cap)
            cap = 0;
        else
            cap = cap + (cap >> 1);
        if (cap < (unsigned)fn_00546320(self, 0) + count)
            cap = (unsigned)fn_00546320(self, 0) + count;

        int newvec = fn_00542de0(alloc, 0, (int)cap);
        int newlast = newvec;
        try {
            newlast = fn_00545fa0(self, 0, (int)pFirst, where, newvec);
            newlast = fn_00541540(self, 0, newlast, (int)count, (int)val);
            fn_00545fa0(self, 0, where, (int)pLast, newlast);
        } catch (...) {
            fn_005414a0(self, 0, newvec, newlast);
            fn_00543610(alloc, 0, newvec, (int)cap);
            throw;
        }
        count += (unsigned)fn_00546320(self, 0);
        if (pFirst) {
            fn_005414a0(self, 0, (int)pFirst, (int)pLast);
            fn_00543610(alloc, 0, (int)pFirst, (int)(pEnd - pFirst));
        }
        pEnd = (int*)newvec + cap;
        pLast = (int*)newvec + count;
        pFirst = (int*)newvec;
    }
    else if ((unsigned)(pLast - (int*)where) < count) {
        RefElem tmp(*val);
        fn_00545fa0(self, 0, where, (int)pLast, (int)((int*)where + count));
        try {
            fn_00541540(self, 0, (int)pLast, (int)(count - (unsigned)(pLast - (int*)where)), (int)&tmp);
        } catch (...) {
            fn_005414a0(self, 0, (int)((int*)where + count), (int)(pLast + count));
            throw;
        }
        pLast = pLast + count;
        fn_00545fd0(where, (int)((char*)pLast - count * 4), &tmp);
    }
    else {
        RefElem tmp(*val);
        int* oldLast = pLast;
        pLast = (int*)fn_00545fa0(self, 0, (int)(oldLast - count), (int)oldLast, (int)pLast);
        fn_00546000(where, (int)((char*)oldLast - count * 4), (int)oldLast);
        fn_00545fd0(where, (int)((int*)where + count), &tmp);
    }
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
