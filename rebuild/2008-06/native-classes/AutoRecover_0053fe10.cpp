// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: RenderLib/Material2008.h pulls in OgreMaterial.h, which is not available here.
// To avoid including it I declare a minimal local AggregateChunk with the real
// member name; makeMesh is defined elsewhere (AggregateChunkBuild2008.cpp).
// Assumes makeMesh is non-virtual and not in a namespace.
class AggregateChunk {
public:
    void makeMesh();
};

// INFERRED: all the opaque helper types below are guesses; the symbol names in the
// disassembly comments do not match the real callees.
struct Pair2 { int a; int b; };

extern "C" unsigned dat_00942df8;
extern "C" int dat_00972890;

namespace Ogre { class ConvexBody { public: unsigned getPolygonCount() const; }; }
// 00546320: Ogre::ConvexBody::getPolygonCount (registry mangling; local decl of real API).
#include <algorithm>
// 004fd410: std::max<unsigned> (registry ??$max@I@std@@YAABIABI0@Z).

extern "C" int __fastcall fn_005528a0(void* self, int unusedEdx, int a1);
extern "C" Pair2* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair2* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00545da0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00552bb0(void* self, int unusedEdx, int a1);
extern "C" char __fastcall fn_00541120(void* self, int unusedEdx);
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
extern "C" void* __fastcall fn_00551f30(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540690(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540530(void* self, int unusedEdx, void* a1);
// 00402410: validity test - first dword non-null (proven body AutoRecover_00402410.cpp).
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx)
{
    return *(void**)self != 0;
}
namespace G3D {
class VertexAndPixelShader;
class Texture;
template <class T> class ReferenceCountedPointer {
public:
    T* m_pointer;
    ReferenceCountedPointer();                    // 005410b0
    ~ReferenceCountedPointer();
    ReferenceCountedPointer& operator=(T* p); // 00598fa0 setPointer via public operator=
};
}
namespace Wml {
class MTVertex;
template <class T> class UnorderedSet {
public:
    int GetQuantity() const; // 00540e80
};
}
// 00545e30: ctor-style helper - field0 = 0, then texture pointer = GetQuantity(arg1)
// (proven body AutoRecover_00545e30.cpp; the private setPointer call is expressed as the
// public operator=).
extern "C" int __fastcall fn_00545e30(void* self, int unusedEdx, void* a1)
{
    *(int*)self = 0;
    *reinterpret_cast<G3D::ReferenceCountedPointer<G3D::Texture>*>(self) =
        (G3D::Texture*)reinterpret_cast<Wml::UnorderedSet<Wml::MTVertex>*>(a1)->GetQuantity(); // 00598fa0
    return (int)self;
}
#include <set>
// 005404d0: std::_Tree<_Tset_traits<int,...>> destructor wrapper (body AutoRecover_005404d0.cpp;
// set member at self+8, registry ??1?$_Tree@V?$_Tset_traits@H...).
extern "C" int __fastcall fn_005404d0(void* self, int unusedEdx)
{
    reinterpret_cast<std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >*>((char*)self + 8)->std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::~_Tree();
    return 0;
}

extern "C" int __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, const void* other);
// INFERRED: checked-iterator operator== (proven body AutoRecover_00540ed0.cpp): iterator base at +0, pointer at +4.
struct CheckedIter540F20B { void* _Container; void* _Ptr; };
extern "C" bool __fastcall fn_00540ed0(CheckedIter540F20B* self, int unusedEdx, const CheckedIter540F20B* right)
{
    if (!((const std::_Iterator_base_aux*)self)->_Has_container() || !fn_004d71d0(self, 0, right)) {
        _invalid_parameter_noinfo();
    }
    return self->_Ptr == right->_Ptr;
}
// 00540f20: operator!= is !(operator==) (AutoRecover_00540f20.cpp form, registry ??9SortedVertex).
extern "C" char __fastcall fn_00540f20(void* self, int unusedEdx, void* other)
{
    return (char)!(fn_00540ed0((CheckedIter540F20B*)self, 0, (const CheckedIter540F20B*)other) & 0xFF);
}
extern "C" void* __fastcall fn_005462c0(void* self, int unusedEdx);
// (std::_Iterator_base_aux is the real type already included in this TU)
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
// 00544500: checked vector iterator operator- (proven body AutoRecover_00544500.cpp).
extern "C" int __fastcall fn_00544500(void* self, int unusedEdx, void* other)
{
    struct VecIter { int proxy; int* ptr; };
    VecIter* a = (VecIter*)self;
    VecIter* b = (VecIter*)other;
    if (!fn_00402410(self, 0) ||
        !reinterpret_cast<std::_Iterator_base_aux*>(self)->_Same_container(
            *reinterpret_cast<std::_Iterator_base_aux*>(other))) {
        _invalid_parameter_noinfo();
    }
    return (int)(a->ptr - b->ptr);
}
namespace Wml {
template <class Real> class ConvexHull2 {
public:
    class SortedVertex {
    public:
        Real x, y;
        int index;
        bool operator==(const SortedVertex& rkV) const;
    };
};
template <> bool ConvexHull2<float>::SortedVertex::operator==(const SortedVertex& rkV) const
{
    return fn_00544500(const_cast<SortedVertex*>(this), 0, (void*)&rkV) != 0;
}
}
// 005411a0: SortedVertex operator== wrapper (proven body AutoRecover_005411a0.cpp).
extern "C" int __fastcall fn_005411a0(void* self, int unusedEdx, void* other)
{
    return (int)reinterpret_cast<const Wml::ConvexHull2<float>::SortedVertex*>(self)->operator==(
        *reinterpret_cast<const Wml::ConvexHull2<float>::SortedVertex*>(other));
}
namespace RBX { namespace RenderNew { class TextureProxy; } }
// 005410b0: G3D::ReferenceCountedPointer<RBX::RenderNew::TextureProxy> default ctor (registry mangling).
extern "C" int __fastcall fn_00540f50(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00541180(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e6030(void* self, int unusedEdx, int a1);
// 00541100: std::set<int> copy ctor (registry ??0?$set@H...@std@@QAE@ABV01@@Z) - placement-new at call.
// 00540e80: Wml::UnorderedSet<Wml::MTVertex>::GetQuantity (registry mangling ?GetQuantity@
// ?$UnorderedSet@VMTVertex@Wml@@@Wml@@QBEHXZ; the sketch char* return was wrong - it is int).
// 00502a70: G3D::ReferenceCountedPointer<VertexAndPixelShader>::zeroPointer (registry mangled
// name; defined via qualified destructor call - private method).
extern "C" int __fastcall fn_00502a70(void* self, int unusedEdx)
{
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>(self)->~ReferenceCountedPointer();
    return (int)self;
}
namespace RakNet { class BitStream { public: int GetWriteOffset() const; }; }
// 0071f210: RakNet::BitStream::GetWriteOffset (registry ?GetWriteOffset@BitStream@RakNet@@QBEHXZ).
namespace RBX { namespace RenderBase {
class Chunk;
class SceneManager {
protected:
    void removeFromScene(const G3D::ReferenceCountedPointer<Chunk>& chunk); // 004d8320
};
class SimpleSceneManager : public SceneManager {
public:
    virtual void addModel(const G3D::ReferenceCountedPointer<Chunk>& model); // 004d7db0
};
struct SceneManagerAccess : SceneManager {
    void remove(const G3D::ReferenceCountedPointer<Chunk>& c) { removeFromScene(c); }
};
} }
// 004d7db0: SimpleSceneManager::addModel; 004d8320: SceneManager::removeFromScene (registry manglings).
// (fn_004d7db0: SimpleSceneManager::addModel declared above)

extern "C" void __fastcall fn_0053fe10(char* self, int unusedEdx, void* sceneMgr, int a2, int a3)
{
    void* body = self + 0xc;

    if (reinterpret_cast<Ogre::ConvexBody*>(body)->getPolygonCount() * 4 < dat_00942df8)
        return;

    unsigned q = reinterpret_cast<Ogre::ConvexBody*>(body)->getPolygonCount() / dat_00942df8;
    unsigned one = 1;
    unsigned v = std::max<unsigned>(one, q); // 004fd410

    char grid[0x30];
    fn_005528a0(grid, 0, (int)v);

    Pair2 tmpA, tmpB;
    Pair2* pMax = fn_00540660(body, 0, &tmpA);
    Pair2* pMin = fn_00540630(body, 0, &tmpB);
    fn_00545da0(grid, 0, pMin->a, pMin->b, pMax->a, pMax->b);
    fn_00540780(body, 0);

    void* cell = fn_00552bb0(grid, 0, 5);

    Pair2 cur, end;
    fn_00540630(cell, 0, &cur);
    fn_00540660(cell, 0, &end);

    for (;; fn_00541160(&cur, 0))
    {
        if (!fn_00540f20(&cur, 0, &end))
            break;

        Pair2 ib, ie;
        char* inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540630(inner, 0, &ib);
        inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540660(inner, 0, &ie);

        if (fn_005411a0(&ie, 0, &ib) < 4)
            continue;

        char chunkPtr[4];
        new (chunkPtr) G3D::ReferenceCountedPointer<RBX::RenderNew::TextureProxy>(); // 005410b0

        for (;; fn_00540f50(&ib, 0))
        {
            if (!fn_00540f20(&ib, 0, &ie))
                break;

            char item[4];
            fn_004e6030(item, 0, *fn_00541180(&ib, 0));

            if (!fn_00541120(chunkPtr, 0))
            {
                void* mem = ::operator new(0x108); // 006a0920
                void* obj = 0;
                if (mem)
                    obj = fn_00551f30(mem, 0, item);
                new (chunkPtr) std::set<int>(*reinterpret_cast<const std::set<int>*>(obj)); // 00541100
            }

            fn_00540690((void*)(reinterpret_cast<Wml::UnorderedSet<Wml::MTVertex>*>(chunkPtr)->GetQuantity() + 0xf0), 0, item);
            fn_00540530((char*)reinterpret_cast<RakNet::BitStream*>(item)->GetWriteOffset() + 0x20, 0, chunkPtr);
            dat_00972890 = dat_00972890 + 1;
            reinterpret_cast<RBX::RenderBase::SceneManagerAccess*>(sceneMgr)->remove(*reinterpret_cast<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>*>(&item)); // 004d8320
            fn_00502a70(item, 0);
        }

        if (fn_00402410(chunkPtr, 0))
        {
            // INFERRED: AggregateChunk is the object held by the pointer.
            ((AggregateChunk*)reinterpret_cast<Wml::UnorderedSet<Wml::MTVertex>*>(chunkPtr)->GetQuantity())->makeMesh();
            char copy[4];
            fn_00545e30(copy, 0, chunkPtr);
            reinterpret_cast<RBX::RenderBase::SimpleSceneManager*>(sceneMgr)->addModel(*reinterpret_cast<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>*>(&copy)); // 004d7db0
            fn_00502a70(copy, 0);
        }
        fn_00502a70(chunkPtr, 0);
    }

    fn_005404d0(grid, 0);
}
