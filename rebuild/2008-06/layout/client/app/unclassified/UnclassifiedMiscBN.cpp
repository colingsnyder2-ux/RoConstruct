// INFERRED: this looks like std::vector<T>::insert(iterator where, const T& val), returning
// the new iterator through a hidden sret pointer (a1). The checked iterator is 8 bytes
// (a2/a3). It calls _Insert_n(where, 1, val) and returns begin() + offset.

extern "C" int __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540630(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00544500(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00542a50(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+ with hidden return pointer, three stack args
extern "C" int __fastcall fn_00546770(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4)
{
    int tmp1[2];
    int tmp2[2];
    int offset;

    if (fn_00546320(self, 0) == 0)
        offset = 0;
    else
        offset = fn_00544500(&a2, 0, fn_00540630(self, 0, (int)tmp1));

    fn_00542a50(self, 0, a2, a3, 1, a4);
    fn_00546770((void*)fn_00540630(self, 0, (int)tmp2), 0, (int)tmp2, a1, offset);
    return a1;
}

// INFERRED: this is std::vector<ConvexClipper<float>::Vertex>::_Ufill(dest, count, val),
// returning dest + count. Vertex is 4 bytes (the return uses a *4 scale).
// The allocator lives at this+8; the debug-iterator proxy is not modelled.
struct Vertex
{
    int v;
};

struct VertexAllocator
{
    char dummy;
};

struct VertexVector
{
    int pad0;
    int pad1;
    VertexAllocator alloc; // at +8
};

// std::_Uninit / unchecked_uninitialized_fill_n<Vertex*, unsigned, Vertex, allocator<Vertex>>
extern "C" void fn_00545f50(Vertex* first, unsigned int count, const Vertex* val, VertexAllocator* al);

extern "C" Vertex* __fastcall fn_00541540(VertexVector* self, int unusedEdx, Vertex* first, unsigned int count, const Vertex* val)
{
    fn_00545f50(first, count, val, &self->alloc);
    return first + count;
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

// INFERRED: this is std::set<int>::_Tidy() (erase(begin(), end()), destroy the
// head node's pointer fields, deallocate the head, zero the head and size).

struct Iter8 { int a; int b; };

extern "C" Iter8* __fastcall fn_005409b0(void* self, int unusedEdx, Iter8* out);
extern "C" Iter8* __fastcall fn_0054f140(void* self, int unusedEdx, Iter8* out);
extern "C" int __fastcall fn_00542fe0(void* self, int unusedEdx, Iter8* ret, int a2, int a3, int a4, int a5);
// INFERRED: the disassembly shows "add esp,4" after these two, so they are cdecl.
extern "C" int fn_0054c630(int a1);
extern "C" int fn_0054c640(int a1);
extern "C" int fn_00541da0(int a1);
extern "C" void __fastcall fn_0054f900(void* self, int unusedEdx, int ptr);
extern "C" void __fastcall fn_00543610(void* self, int unusedEdx, int ptr, int count);

extern "C" void __fastcall fn_00541ca0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    Iter8 tmpEnd;
    Iter8 tmpBegin;
    Iter8 tmpRet;

    Iter8 endIt = *fn_005409b0(self, 0, &tmpEnd);
    Iter8 beginIt = *fn_0054f140(self, 0, &tmpBegin);

    fn_00542fe0(self, 0, &tmpRet, beginIt.a, beginIt.b, endIt.a, endIt.b);

    fn_0054f900(p + 0x10, 0, fn_0054c630(*(int*)(p + 0x18)));
    fn_0054f900(p + 0x10, 0, fn_0054c640(*(int*)(p + 0x18)));
    fn_0054f900(p + 0x10, 0, fn_00541da0(*(int*)(p + 0x18)));
    fn_00543610(p + 0xc, 0, *(int*)(p + 0x18), 1);

    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1c) = 0;
}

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
