// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
extern "C" void __fastcall fn_00540dc0(void* tree, int unusedEdx);
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    fn_00540dc0(self + 8, 0);
}

// INFERRED: the object is a std::vector<int>-like container (size()/capacity() helpers
// are mis-named in the symbol comments); the field at +0x10 is the "last" iterator used
// by the in-place fill path.
struct IntVecLike {
    int pad0[4];
    int last;   // +0x10
};

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);   // size()
extern "C" unsigned __fastcall fn_005462e0(void* self, int unusedEdx);   // capacity()
extern "C" int __fastcall fn_00541540(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

extern "C" void __fastcall fn_00540690(IntVecLike* self, int unusedEdx, int value)
{
    if (fn_00546320(self, 0) < fn_005462e0(self, 0)) {
        self->last = fn_00541540(self, 0, self->last, 1, value);
    } else {
        int tmp[2];
        int out[2];
        int* p = (int*)fn_00540660(self, 0, (int)tmp);
        int pair[2];
        pair[0] = p[0];
        pair[1] = p[1];
        fn_00541380(self, 0, (int)out, pair[0], pair[1], value);
    }
}

// INFERRED: vector-like container erase(); layout and arg types from disassembly only.
struct Obj40710 {
    int pad[4];
    char* last; // +0x10
};

extern "C" char* fn_00545e60(char* first, char* last, char* dest);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00540710(Obj40710* self, int unusedEdx, int a1, int a2, int a3)
{
    fn_00545e60((char*)a3 + 4, self->last, (char*)a3);
    fn_005414a0(self, 0, (int)(self->last - 4), (int)self->last);
    self->last = self->last - 4;
    fn_00541360(self, 0, a1, a2, a3);
    return a1;
}

// INFERRED: types are guesses from the disassembly. The names in the callee comments are mislabeled symbols.
struct Iter { int a; int b; };
struct Holder { int v; };

extern "C" int __fastcall fn_00541c70(void* self, int unusedEdx, Iter* out, int key);
extern "C" int __fastcall fn_005409b0(void* self, int unusedEdx, Iter* out);
extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);
extern "C" int fn_0054c610(int a1);
extern "C" int __fastcall fn_00542680(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_005411e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00541d70(void* self, int unusedEdx, int key, int val);
extern "C" int __fastcall fn_005410b0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e20(void* self, int unusedEdx);
extern "C" Iter* __fastcall fn_00541650(void* self, int unusedEdx, Iter* out, int a, int b, int c);
extern "C" int __fastcall fn_00541e00(void* self, int unusedEdx, int key);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00542640(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540830(char* self, int unusedEdx, int key)
{
    Iter it;
    Iter tmp;
    Holder h;
    Holder g;
    fn_00541c70(self, 0, &it, key);
    if (!(fn_00540ed0(&it, 0, fn_005409b0(self, 0, &tmp)) & 0xff)) {
        int t = fn_0054c610(fn_0054bf70(&it, 0));
        if (!(fn_00541d70(self + 8, 0, key, t) & 0xff))
            goto done;
    }
    {
        Iter saved = it;
        int r1 = fn_005410b0(&h, 0);
        int r2 = fn_00542680(&g, 0, key, r1);
        Iter* res = fn_00541650(self, 0, &tmp, saved.a, saved.b, r2);
        it = *res;
        fn_005411e0(&g, 0);
        fn_00540e20(&h, 0);
    }
done:
    fn_00542640(&it, 0);
}

// INFERRED: this looks like std::set<int>::_Erase(_Nodeptr). Disassembly shows the
// helpers 541d90/541da0/54c630 are called cdecl with one stack arg (no ecx setup),
// so they are declared cdecl here rather than with the suggested __fastcall form.
extern "C" char* fn_00541d90(int node);   // _Isnil(node) field address
extern "C" int*  fn_00541da0(int node);   // _Right(node) field address
extern "C" int*  fn_0054c630(int node);   // _Left(node) field address
extern "C" int __fastcall fn_005442d0(void* self, int unusedEdx, int a1);   // destroy (this+0xc)
extern "C" int __fastcall fn_00543610(void* self, int unusedEdx, int a1, int a2); // deallocate (this+0xc)
extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1);

extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1)
{
    int node = a1;
    while (*fn_00541d90(node) == 0) {
        fn_00541ef0(self, 0, *fn_00541da0(node));
        int cur = node;
        node = *fn_0054c630(node);
        fn_005442d0((char*)self + 0xc, 0, cur);
        fn_00543610((char*)self + 0xc, 0, cur, 1);
    }
    return 0;
}

namespace G3D {
    // INFERRED: minimal local stand-in for G3D::AtomicInt32 (real header not shown)
    class AtomicInt32 {
    public:
        int value;
        void increment();
    };
}

// INFERRED: referenced object has a G3D::AtomicInt32 refcount at offset 4
struct RefCountedObj {
    int vtableOrPad;
    G3D::AtomicInt32 refCount;
};

// INFERRED: intrusive smart-pointer-like holder; pointer stored at offset 0
struct RefHolder {
    RefCountedObj* ptr;
};

// INFERRED: the disassembly pushes no stack args for this call (release of current pointer)
extern "C" int __fastcall fn_00542580(void* self, int unusedEdx);

extern "C" void __fastcall fn_005425f0(RefHolder* self, int unusedEdx, RefCountedObj* p)
{
    if (p != self->ptr) {
        fn_00542580(self, 0);
        if (p) {
            self->ptr = p;
            self->ptr->refCount.increment();
        }
    }
}

// INFERRED: local minimal class declaration; real Wml header not available.
namespace Wml {
template <class Real> class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
    };
};
}

extern "C" void __fastcall fn_005445b0(void* self, int unusedEdx);

template <>
Wml::ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005445b0(this, 0);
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
