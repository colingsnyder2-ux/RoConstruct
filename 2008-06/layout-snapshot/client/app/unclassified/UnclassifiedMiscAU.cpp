// INFERRED: object whose first dword is a pointer/handle; returns true when it is null.
struct fn_0054112_Obj {
    void* first;
};

extern "C" bool __fastcall fn_00541120(fn_0054112_Obj* self, int unusedEdx)
{
    return self->first == 0;
}

// INFERRED: no class header was provided, so this minimal ConvexHull2 template
// is declared locally to produce the right mangled name. The members of
// SortedVertex are guesses, and the body forwards to fn_00544500 and returns
// its result as a bool.

extern "C" bool __fastcall fn_00544500(void* self, int unusedEdx, int a1);

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        // INFERRED: layout of the members is a guess (a 2D point plus an index)
        Real x, y;
        int  index;

        bool operator==(const SortedVertex& rkV) const;
    };
};

template <>
bool ConvexHull2<float>::SortedVertex::operator==(const SortedVertex& rkV) const
{
    return fn_00544500(const_cast<SortedVertex*>(this), 0, (int)&rkV);
}

} // namespace Wml

// INFERRED: this looks like a destructor body. It destroys a Wml ConvexHull3<float>::Triangle
// member at offset 0xc, then runs the base/cleanup helper fn_00540370 on the object.
// The original SEH frame (try level 0 then -1) comes from the member's unwind registration.
// This file does not reproduce that frame.

extern "C" void __fastcall fn_00540e20(void* self, int unusedEdx); // ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
extern "C" int __fastcall fn_00540370(void* self, int unusedEdx);

extern "C" void __fastcall fn_005411e0(void* self, int unusedEdx)
{
    fn_00540e20(static_cast<char*>(self) + 0xc, 0);
    fn_00540370(self, 0);
}

// INFERRED: cache lookup of a material by tint, with a weak-pointer map under GuidRegistryMutex.
// Signature guessed from the disassembly (ret 16: out pointer plus Color3 passed by value in 3 dwords).
// Every callee is declared as an opaque fn_ extern. The body is only a best-effort sketch. It has not been compiled or diffed.

struct Color3Args { float r, g, b; };

extern "C" void fn_00557330(void (*fn)(), long* flag);                                    // boost::call_once
extern "C" void fn_00563090(void* mutex);                                                 // GuidRegistryMutex::lock
extern "C" void fn_005630e0(void* mutex);                                                 // GuidRegistryMutex::unlock
extern "C" void* __fastcall fn_004f1710(void* map, int unusedEdx, void* key, void* outPtr); // map::operator[]
extern "C" void __fastcall fn_004f0c40(void* weakPtr, int unusedEdx, void* strongPtr);    // weak = strong
extern "C" void* __fastcall fn_004f0a20(void* self, int unusedEdx, void* out, Color3Args tint); // getSurfacesTexture
extern "C" void* fn_00551730();                                                           // Part::getMaterial
extern "C" void __fastcall fn_00598fa0(void* ptr, int unusedEdx, void* p);                // setPointer

extern void* g_materialCache; // INFERRED: 0x972880 map object, mutex at +0x40

extern "C" void** __fastcall fn_004f1c60(void* self, int unusedEdx, void** out, float r, float g, float b)
{
    void* cache = g_materialCache;
    void* mutex = (char*)cache + 0x40;
    fn_00563090(mutex);
    *out = 0;
    // INFERRED: find(key); on miss build a new material for the tint and cache it via map[key] = ptr.
    Color3Args tint = { r, g, b };
    void* mat = fn_004f0a20(self, 0, 0, tint);
    fn_00598fa0(out, 0, mat);
    fn_004f0c40(fn_004f1710(cache, 0, &tint, out), 0, out);
    fn_005630e0(mutex);
    return out;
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
