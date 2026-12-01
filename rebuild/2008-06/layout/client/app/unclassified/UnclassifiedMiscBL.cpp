extern "C" int __fastcall fn_00541ca0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00541240(void* self, int unusedEdx);

// INFERRED: models the base-class destructor call (unwind state 0 around the body).
struct BaseDtorGuard {
    void* p;
    explicit BaseDtorGuard(void* s) : p(s) {}
    ~BaseDtorGuard() { fn_00541240(p, 0); }
};

extern "C" void __fastcall fn_00540950(void* self, int unusedEdx)
{
    BaseDtorGuard guard(self);
    fn_00541ca0(self, 0);
}

// INFERRED: this is a std::set<int> default constructor wrapper. It calls
// _Tree(const less<int>&, const allocator<int>&) with two empty-object
// temporaries. The allocator reference comes from an identical-COMDAT-folded
// stub (named XMin in the symbol table) called on a one-byte local.

extern "C" void* __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00541db0(void* self, int unusedEdx, void* lessRef, void* allocRef);

extern "C" void* __fastcall fn_00540a80(void* self, int unusedEdx)
{
    char allocObj;
    char lessObj;
    void* allocRef = fn_0054e310(&allocObj, 0);
    fn_00541db0(self, 0, &lessObj, allocRef);
    return self;
}

// INFERRED: iterator = 2 dwords (checked iterator), result of fn_00541ed0 is a 16-byte iterator range
struct FnRange { int f0, f1, l0, l1; };

extern "C" FnRange* __fastcall fn_00541ed0(void* self, int unusedEdx, FnRange* out, int arg);
extern "C" void fn_00545ed0(int f0, int f1, int l0, int l1, int* n);
extern "C" int __fastcall fn_00541e20(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int arg)
{
    FnRange r;
    int buf[2];
    int n;
    fn_00541ed0(self, 0, &r, arg);
    n = 0;
    fn_00545ed0(r.f0, r.f1, r.l0, r.l1, &n);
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
extern "C" void** __fastcall fn_005508e0(void* self, int unusedEdx);
// INFERRED: _Rmost()
extern "C" void** __fastcall fn_0054cec0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540d60(TreeSetInt* self, int unusedEdx)
{
    fn_00541ef0(self, 0, *fn_005423f0(self, 0));
    *fn_005423f0(self, 0) = self->myhead;
    self->mysize = 0;
    *fn_005508e0(self, 0) = self->myhead;
    *fn_0054cec0(self, 0) = self->myhead;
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

// INFERRED: unknown class; self+4 holds a G3D::Texture*, result is a ReferenceCountedPointer<Texture> built in the caller-supplied slot (ret 4).
// Disassembly shows a frame-local flag [ebp-4] set to 0 then |= 1 (unwind/temp-construct flag), no other use.
struct Texture;
struct RcpTexture { Texture* p; };
struct Holder { int pad; Texture* tex; };

extern "C" RcpTexture* __fastcall fn_004e6030(RcpTexture* self, int unusedEdx, Texture* t);

extern "C" RcpTexture* __fastcall fn_00540f70(Holder* self, int unusedEdx, RcpTexture* out)
{
    int flags = 0;
    fn_004e6030(out, 0, self->tex);
    flags |= 1;
    (void)flags;
    return out;
}

#include <ios>
#include <new>

// INFERRED: minimal declaration of RakNet::BitStream; only GetWriteOffset is needed here.
namespace RakNet {
class BitStream {
public:
    int GetWriteOffset() const;
};
}

extern "C" int __fastcall fn_00542770(void* self, int unusedEdx, int a1);

// INFERRED: the class derives from std::ios_base (ios_base ctor is called first),
// then its vtable is set, the dword at +4 is cleared, and an init helper is called
// with the BitStream write offset.
struct Fn00540fb0Stream : public std::ios_base {
    Fn00540fb0Stream(RakNet::BitStream* bs)
        : std::ios_base()
    {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 4) = 0;
        fn_00542770(this, 0, bs->GetWriteOffset());
    }
    virtual ~Fn00540fb0Stream() {}
};

extern "C" void* __fastcall fn_00540fb0(void* self, int unusedEdx, RakNet::BitStream* bs)
{
    return new (self) Fn00540fb0Stream(bs);
}

// INFERRED: no class header was provided, so this is a minimal local mirror of
// G3D::ReferenceCountedPointer<G3D::Texture>. Its layout is a single pointer member.
// setPointer is declared but not defined, so it links to the original symbol
// ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z (0x598fa0).
namespace G3D {

class Texture;

template <class T>
class ReferenceCountedPointer {
public:
    T* m_pointer;
    void setPointer(T* p);
};

typedef ReferenceCountedPointer<Texture> TexturePtr;

} // namespace G3D

// INFERRED: this is the ReferenceCountedPointer<Texture> copy constructor.
// It sets m_pointer to NULL, calls setPointer(other.m_pointer), and returns this.
extern "C" G3D::TexturePtr* __fastcall fn_005410d0(G3D::TexturePtr* self, int unusedEdx, G3D::TexturePtr* other)
{
    self->m_pointer = 0;
    self->setPointer(other->m_pointer);
    return self;
}
