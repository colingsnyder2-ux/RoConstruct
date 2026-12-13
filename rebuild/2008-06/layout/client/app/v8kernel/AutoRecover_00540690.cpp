// INFERRED: the object is a std::vector<int>-like container (size()/capacity() helpers
// are mis-named in the symbol comments); the field at +0x10 is the "last" iterator used
// by the in-place fill path.
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)
struct IntVecLike {
    int pad0[4];
    int last;   // +0x10
};

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);   // size()
extern "C" unsigned __fastcall fn_005462e0(void* self, int unusedEdx);   // capacity()
#include <memory>
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; }; }
// 00541540: std::vector<ConvexClipper<float>::Vertex>::_Ufill - proven body AutoRecover_00541540.cpp;
// the inner call is stdext::unchecked_uninitialized_fill_n (00545f50, registry mangling).
extern "C" int __fastcall fn_00541540(void* self, int unusedEdx, int first, int count, int val)
{
    stdext::unchecked_uninitialized_fill_n(
        reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(first), (unsigned)count,
        *reinterpret_cast<const Wml::ConvexClipper<float>::Vertex*>(val),
        *reinterpret_cast<std::allocator<Wml::ConvexClipper<float>::Vertex>*>((char*)self + 8));
    return first + count * 4;
}
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

extern "C" void __fastcall fn_00540690(IntVecLike* self, int unusedEdx, int value)
{
    if (fn_00546320(self, 0) < fn_005462e0(self, 0)) {
        self->last = fn_00541540(self, 0, self->last, 1, (int)&value);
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

#include <memory>
// 00545e60: stdext::unchecked_copy<ConvexClipper<float>::Vertex*, ConvexClipper<float>::Vertex*>
// (registry mangling; ConvexClipper declared earlier in this unit).
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00540710(Obj40710* self, int unusedEdx, int a1, int a2, int a3)
{
    stdext::unchecked_copy(reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>((char*)a3 + 4),
                       reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(self->last),
                       reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>((char*)a3)); // 00545e60
    fn_005414a0(self, 0, (int)(self->last - 4), (int)self->last);
    self->last = self->last - 4;
    fn_00541360(self, 0, a1, a2, a3);
    return a1;
}

// INFERRED: no class headers were visible, so every type below is a file-local stand-in
// and every callee is declared with the fn_<addr> convention. The result is a best-effort
// reconstruction, not a verified byte match.

struct RcPtr { void* p; };                 // G3D::ReferenceCountedPointer<T> stand-in
struct Color3 { float r, g, b; };

struct MaterialKey {                       // PlayerNativeMaterial::Attributes (INFERRED layout)
    int   kind;
    float a;
    float b;
};

struct WeakRcPtr { void* p; };

struct MapNode {
    char      pad[0x18];
    MaterialKey key;                       // INFERRED
    WeakRcPtr   value;
};

struct RegistryMutex { int dummy; };

struct Registry {
    char pad0[0x20];
    char mapStorage[0x20];                 // std::map<Attributes, WeakRcPtr> lives at +0x20
    RegistryMutex mutex;                   // +0x40
};

struct MaterialObj {                       // INFERRED vtable usage
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(RcPtr tex, Color3 white, float g0, float g1, float x, float a);
};

extern Registry* g_registry;               // [0x972880]
extern long      g_onceFlag;               // [0x972884]
extern float     g_const0;                 // [0x941d5c]
extern float     g_const1;                 // [0x941d60]

extern "C" {
void  __fastcall fn_00563090(RegistryMutex* m, int);              // lock
void  __fastcall fn_005630e0(RegistryMutex* m, int);              // unlock
void  __fastcall fn_004f0d40(void* map, int, MapNode** itOut, MaterialKey* key);        // find
RcPtr* __fastcall fn_004e6c00(WeakRcPtr* w, int, RcPtr* out);                           // createStrongPtr
void  __fastcall fn_00598fa0(RcPtr* self, int, void* p);                                // setPointer
void* fn_00551730();                                                                    // new material
const Color3* fn_00514a60();                                                            // Color3::white
WeakRcPtr* __fastcall fn_004f1710(void* map, int, MaterialKey* key);                    // map::operator[]
void  __fastcall fn_004f0c40(WeakRcPtr* self, int, RcPtr* src);                         // weak = strong
void  fn_004f1a00();                                                                    // once init
}

struct GuidLock {
    RegistryMutex* m;
    explicit GuidLock(RegistryMutex* mm) : m(mm) { fn_00563090(m, 0); }
    ~GuidLock() { fn_005630e0(m, 0); }
};

extern "C" RcPtr* __fastcall fn_004f1a60(void* self, int unusedEdx, RcPtr* out, float arg2, float a, float b)
{
    boost::call_once(fn_004f1a00, g_onceFlag);
    Registry* reg = g_registry;
    GuidLock lock(&reg->mutex);

    MaterialKey key;
    key.kind = 0xc2;
    key.a = a;
    key.b = b;

    out->p = 0;
    void* map = reg->mapStorage;

    MapNode* found = 0;
    fn_004f0d40(map, 0, &found, &key);
    MapNode* endNode = *(MapNode**)((char*)map + 0x18);

    if (found != endNode) {
        RcPtr tmp;
        RcPtr* strong = fn_004e6c00(&found->value, 0, &tmp);
        fn_00598fa0(out, 0, strong->p);
        // tmp released by its destructor (InterlockedDecrement / zeroWeakPointers / delete)
    }

    if (out->p == 0) {
        fn_00598fa0(out, 0, fn_00551730());
        MaterialObj* m = (MaterialObj*)out->p;
        if (a == 1.0f) {
            m->v1();
        } else {
            Color3 white = *fn_00514a60();
            RcPtr copy;
            copy.p = 0;
            fn_00598fa0(&copy, 0, out->p);
            m->v3(copy, white, g_const0, g_const1, arg2, a);
        }
        WeakRcPtr* slot = fn_004f1710(map, 0, &key);
        fn_004f0c40(slot, 0, out);
    }
    return out;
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
namespace Wml {
template <class Real>
class ConvexHull3 {
public:
    class Triangle {
    public:
        virtual ~Triangle();
    };
};
}
// 00540e20: Wml::ConvexHull3<float>::Triangle destructor (??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ).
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
        reinterpret_cast<Wml::ConvexHull3<float>::Triangle*>(&h)->Wml::ConvexHull3<float>::Triangle::~Triangle(); // 00540e20
    }
done:
    fn_00542640(&it, 0);
}

// INFERRED: this is a std::set<int> default constructor wrapper. It calls
// _Tree(const less<int>&, const allocator<int>&) with two empty-object
// temporaries. The allocator reference comes from an identical-COMDAT-folded
// stub (named XMin in the symbol table) called on a one-byte local.

extern "C" void* __fastcall fn_0054e310(void* self, int unusedEdx);
#include <set>
#include <new>
// 00541db0: std::_Tree<_Tset_traits<int,less<int>,allocator<int>,0>>::_Tree(const less<int>&,
// const allocator<int>&) (registry mangling; set<int> default-ctor body).
typedef std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > SetIntTree541db0;

extern "C" void* __fastcall fn_00540a80(void* self, int unusedEdx)
{
    char allocObj;
    char lessObj;
    void* allocRef = fn_0054e310(&allocObj, 0);
    new (self) SetIntTree541db0(*reinterpret_cast<const std::less<int>*>(&lessObj),
                               *reinterpret_cast<const std::allocator<int>*>(allocRef)); // 00541db0
    return self;
}

// INFERRED: iterator = 2 dwords (checked iterator), result of fn_00541ed0 is a 16-byte iterator range
struct FnRange { int f0, f1, l0, l1; };

extern "C" FnRange* __fastcall fn_00541ed0(void* self, int unusedEdx, FnRange* out, int arg);
#include <set>
// 00545ed0: std::_Distance<set<int>::iterator, unsigned> (registry mangling; set<int>::erase(key)).
typedef std::set<int>::iterator SetIntIter545ed0;
extern "C" int __fastcall fn_00541e20(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int arg)
{
    FnRange r;
    int buf[2];
    int n;
    fn_00541ed0(self, 0, &r, arg);
    n = 0;
    std::_Distance(*reinterpret_cast<SetIntIter545ed0*>(&r.f0), *reinterpret_cast<SetIntIter545ed0*>(&r.l0),
                   *reinterpret_cast<unsigned*>(&n)); // 00545ed0
    fn_00541e20(self, 0, (int)buf, r.f0, r.f1, r.l0, r.l1);
    return n;
}

// INFERRED: this looks like std::set<int>::clear() / _Tree::clear():
//   _Erase(_Root()); _Root() = _Myhead; _Mysize = 0; _Lmost() = _Myhead; _Rmost() = _Myhead;
// The class has no known name, so a minimal layout is declared here.
struct TreeSetInt {
    char pad[0x18];
    void* myhead;   // +0x18
    unsigned mysize; // +0x1c
};

// INFERRED: _Parent()/_Root() accessor, returns a reference to the root node pointer.
// Declared with 0 stack args to match the disassembly (no pushes before the call).
extern "C" void** __fastcall fn_005423f0(void* self, int unusedEdx);
// INFERRED: _Erase(node)
extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, void* node);
// INFERRED: _Lmost() (mangled in the original as std::_Tree<...>::_Lmost)
#include <set>
// 005508e0: std::_Tree<_Tset_traits<int,...>>::_Lmost() const (protected; registry mangling),
// reached through a derived-access shim.
struct SetIntTreeAccess5508e0 : std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > {
    void*& lmost() const { return reinterpret_cast<void*&>(_Lmost()); }
};
// INFERRED: _Rmost()
extern "C" void** __fastcall fn_0054cec0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540d60(TreeSetInt* self, int unusedEdx)
{
    fn_00541ef0(self, 0, *fn_005423f0(self, 0));
    *fn_005423f0(self, 0) = self->myhead;
    self->mysize = 0;
    reinterpret_cast<SetIntTreeAccess5508e0*>(self)->lmost() = self->myhead; // 005508e0
    *fn_0054cec0(self, 0) = self->myhead;
}

// INFERRED: class unknown; treated as an opaque object whose first helper takes one dword
struct Obj540e40;

extern "C" int __fastcall fn_005425f0(void* self, int unusedEdx, int a1);

// INFERRED: copy-constructor-like function: passes the first dword of the argument to the helper, returns this
extern "C" Obj540e40* __fastcall fn_00540e40(Obj540e40* self, int unusedEdx, const int* arg)
{
    fn_005425f0(self, 0, *arg);
    return self;
}

// INFERRED: the callee at 0x00542660 carries the same mangled name as the target.
// It is probably an out-of-line initializer for the same nested type, so it is
// declared here as a fixed-name helper taking the object pointer.
extern "C" void __fastcall fn_00542660(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    // INFERRED: member layout is unknown; only the constructor is recovered here.
    class SortedVertex {
    public:
        SortedVertex();
    };
};

template <>
ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_00542660(this, 0);
}

} // namespace Wml
