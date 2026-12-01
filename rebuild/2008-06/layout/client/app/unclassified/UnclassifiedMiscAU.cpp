// INFERRED: std::set<int> node pool-like container; fields +0xc begin, +0x10 size, +0x14 end, node size 0x28
struct Holder {
    int pad0;
    int pad4;
    int pad8;
    int* first;
    int* last;
    int* end;
    void clear();
};

extern "C" int __fastcall fn_005442f0(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_00543610(void* self, int unusedEdx, int ptr, int count);

extern "C" void __fastcall fn_00542500(Holder* self, int unusedEdx)
{
    if (self->first) {
        fn_005442f0(self, 0, (int)self->first, (int)self->last);
        fn_00543610((char*)self + 8, 0, (int)self->first, ((int)self->end - (int)self->first) / 0x28);
    }
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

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

// INFERRED: no class headers were available. This is the scalar body of a
// SceneManager-derived destructor. It sets the vtable, destroys three members
// in reverse order (offsets 0x48, 0x28, 0x08), then runs the base destructor.
// The disassembly shows the SEH unwind-state writes (2, 1, 0, -1), but plain
// C helpers cannot generate those, so they are not reproduced here.

struct SceneManagerDerived {
    void** vtable;   // +0x00
    // members live at +0x08, +0x28 and +0x48; accessed by offset below
};

// INFERRED: the derived class's vtable, referenced as an unknown global symbol.
extern "C" void* g_0082ced0[];

extern "C" void __fastcall fn_00540350(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_00540330(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_004d6f50(void* self, int unusedEdx); // RBX::RenderBase::SceneManager::~SceneManager

extern "C" void __fastcall fn_0053f160(SceneManagerDerived* self, int unusedEdx)
{
    self->vtable = g_0082ced0;
    fn_00540350(reinterpret_cast<char*>(self) + 0x48, 0);
    fn_00540350(reinterpret_cast<char*>(self) + 0x28, 0);
    fn_00540330(reinterpret_cast<char*>(self) + 0x08, 0);
    fn_004d6f50(self, 0);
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
