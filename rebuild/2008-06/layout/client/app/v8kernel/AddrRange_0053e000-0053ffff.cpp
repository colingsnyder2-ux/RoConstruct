// INFERRED: layout and helper signatures taken from the disassembly only; not compiled or diffed.
#include <ios>
namespace RakNet { class BitStream { public: int GetWriteOffset() const; }; } // 0071f210 real API
extern "C" int __fastcall fn_00542770(void* self, int unusedEdx, int a1);
// 00540fb0: stream ctor - std::ios_base init, clear +4, init helper with BitStream write offset
// (proven body AutoRecover_00540fb0.cpp).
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
extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_005410d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005400f0(void* self, int unusedEdx, int a1);
#include <set>
extern "C" int __fastcall fn_0053f4e0(void* self, int unusedEdx, int a1);
// 0053f470: iterate a std::set<int> member at +8, break when fn_0053f4e0(item, arg) is
// true (proven body AutoRecover_0053f470.cpp).
struct Owner53f470 { char pad[8]; std::set<int> items; };
extern "C" int __fastcall fn_0053f470(Owner53f470* self, int unusedEdx, int arg)
{
    std::set<int>::iterator it = self->items.begin();
    std::set<int>::iterator last = self->items.end();
    for (; it != last; ++it) {
        if (fn_0053f4e0((void*)(*it), 0, arg))
            break;
    }
    return 0;
}
extern "C" void __fastcall fn_00541030(void* self);
extern "C" int __fastcall fn_0071f210(int self, int unusedEdx, void* out);
extern "C" void __fastcall fn_004e6c00(int self);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, int a1);
namespace G3D {
class VertexAndPixelShader;
template <class T> class ReferenceCountedPointer {
public:
    ~ReferenceCountedPointer();
};
}
// 00502a70: G3D::ReferenceCountedPointer<VertexAndPixelShader>::zeroPointer (registry mangled
// name; defined via qualified destructor call - private method).
extern "C" void __fastcall fn_00502a70(void* self)
{
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>(self)->~ReferenceCountedPointer();
}

struct Tmp8 { int a, b; };

extern "C" void __fastcall fn_0053f580(char* self, int unusedEdx, int arg)
{
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, (RakNet::BitStream*)arg);
        fn_00540ce0(self + 0x28, 0, (int)&t);
        fn_00541030(&t);
    }
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, (RakNet::BitStream*)arg);
        fn_00540ce0(self + 0x48, 0, (int)&t);
        fn_00541030(&t);
    }
    int ptr[4];
    int r = fn_0071f210(arg, 0, ptr);
    fn_004e6c00(r + 0x20);
    if ((unsigned char)fn_00402410(ptr, 0)) {
        int tmp;
        int copy = fn_005410d0(&tmp, 0, (int)ptr);
        fn_005400f0(self, 0, copy);
        fn_004d8320(self, 0, arg);
    } else {
        fn_004d8320(self, 0, arg);
    }
    fn_0053f470((Owner53f470*)self, 0, arg);
    fn_00502a70(ptr);
}

// INFERRED: the target is an unnamed SceneManager-like clear/destroy routine, so it is declared as a plain fn_ function.
// INFERRED: the disassembly pushes no argument to fn_00540d60, so it is declared with 0 stack args.
//           This deviates from the supplied "1 stack arg" declaration, which would push an extra dword.
// INFERRED: iterator type is an opaque 8-byte struct (the locals sit at ebp-8 and ebp-0x10).

struct FnIter {
    void* a;
    int   b;
};

struct SceneClearSelf;

extern "C" int   __fastcall fn_00540d60(void* self, int unusedEdx);
#include <set>
// 0054f140: std::_Tree<_Tset_traits<int,...>>::begin() (registry mangling).
extern "C" int   __fastcall fn_005409b0(void* self, int unusedEdx, FnIter* out);               // end
extern "C" unsigned char __fastcall fn_00540f20(FnIter* self, int unusedEdx, FnIter* other);   // operator!=
extern "C" char* __fastcall fn_00540e90(FnIter* self, int unusedEdx);                          // operator*
extern "C" void* __fastcall fn_00540e80(void* self, int unusedEdx);                            // GetQuantity-like accessor
extern "C" int   __fastcall fn_005404b0(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00540eb0(FnIter* self, int unusedEdx);                          // operator++
namespace RBX { namespace RenderBase {
class SceneManager { protected: void clearScene(); }; // 004d8310
struct SceneManagerClearAccess4d8310 : SceneManager { void clear() { clearScene(); } };
} }
// 004d8310: RBX::RenderBase::SceneManager::clearScene (protected; registry mangling).

extern "C" void __fastcall fn_0053f6a0(SceneClearSelf* self, int unusedEdx)
{
    char* p = (char*)self;
    fn_00540d60(p + 0x28, 0);
    fn_00540d60(p + 0x48, 0);

    FnIter it;
    FnIter end;
    *reinterpret_cast<std::set<int>::iterator*>(&it) = reinterpret_cast<std::set<int>*>(p + 8)->begin(); // 0054f140
    fn_005409b0(p + 8, 0, &end);

    while (fn_00540f20(&it, 0, &end)) {
        char* v = fn_00540e90(&it, 0);
        void* q = fn_00540e80(v + 0xc, 0);
        fn_005404b0(q, 0);
        fn_00540eb0(&it, 0);
    }

    reinterpret_cast<RBX::RenderBase::SceneManagerClearAccess4d8310*>(self)->clear(); // 004d8310
}
