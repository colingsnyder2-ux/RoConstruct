// INFERRED: iterator/pointer types are opaque; shapes come from the disassembly only.
struct It { int a, b; };

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540630(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" bool __fastcall fn_00540f20(It* self, int unusedEdx, It* other);
extern "C" void* __fastcall fn_00541180(It* self, int unusedEdx);
namespace Wml { template <class Real> class ConvexHull2 { public: struct SortedVertex { SortedVertex(); }; }; }
// 00540f50: Wml::ConvexHull2<float>::SortedVertex::SortedVertex() (proven body AutoRecover_00540f50.cpp).
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540530(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, void* p);
extern "C" int __fastcall fn_00545e30(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d7db0(void* self, int unusedEdx, void* model);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, void* ptr);
extern int g_00972890;

struct Ref {
    void* p;
    ~Ref() { fn_00502a70(this, 0); }
};

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* model, int flag);
};

extern "C" void __fastcall fn_005400f0(Scene* self, int unusedEdx, Ref arg)
{
    It it, end;
    int base = fn_00540e80(&arg, 0) + 0xf0;
    fn_00540630((void*)base, 0, (int)&it);
    for (;;) {
        fn_00540660((void*)(fn_00540e80(&arg, 0) + 0xf0), 0, (int)&end);
        if (!fn_00540f20(&it, 0, &end))
            break;
        void* elem = fn_00541180(&it, 0);
        {
            Ref tmp;
            fn_004e6030(&tmp, 0, 0);
            fn_00540530((void*)(fn_0071f210(elem, 0) + 0x20), 0, (int)&tmp);
        }
        g_00972890 -= 1;
        fn_004d7db0(self, 0, elem);
        self->v4(elem, 1);
        new (&it) Wml::ConvexHull2<float>::SortedVertex(); // 00540f50
    }
    {
        Ref tmp2;
        fn_00545e30(&tmp2, 0, (int)&arg);
        fn_004d8320(self, 0, &tmp2);
    }
    fn_00540780((void*)(fn_00540e80(&arg, 0) + 0xf0), 0);
}

// INFERRED: this looks like std::vector<T>::insert(iterator where, const T& val), returning
// the new iterator through a hidden sret pointer (a1). The checked iterator is 8 bytes
// (a2/a3). It calls _Insert_n(where, 1, val) and returns begin() + offset.

namespace Ogre { class ConvexBody { public: unsigned getPolygonCount() const; }; }
// 00546320: Ogre::ConvexBody::getPolygonCount (registry mangling; local decl of real API).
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

    if (reinterpret_cast<Ogre::ConvexBody*>(self)->getPolygonCount() == 0)
        offset = 0;
    else
        offset = fn_00544500(&a2, 0, fn_00540630(self, 0, (int)tmp1));

    fn_00542a50(self, 0, a2, a3, 1, a4);
    fn_00546770((void*)fn_00540630(self, 0, (int)tmp2), 0, (int)tmp2, a1, offset);
    return a1;
}

// INFERRED: this looks like std::set<int>::_Erase(_Nodeptr). Disassembly shows the
// helpers 541d90/541da0/54c630 are called cdecl with one stack arg (no ecx setup),
// so they are declared cdecl here rather than with the suggested __fastcall form.
extern "C" char* fn_00541d90(int node);   // _Isnil(node) field address
extern "C" int*  fn_00541da0(int node);   // _Right(node) field address
extern "C" int*  fn_0054c630(int node);   // _Left(node) field address
extern "C" int __fastcall fn_005442d0(void* self, int unusedEdx, int a1);   // destroy (this+0xc)
#include <set>
// 00543610: std::allocator<_Tree_nod<_Tset_traits<int,...>>::_Node>::deallocate (registry mangling);
// _Node is protected, named through a derived-access shim.
struct SetIntTreeNode543610 : std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > {
    typedef _Node Node;
};
typedef std::allocator<SetIntTreeNode543610::Node> SetIntNodeAlloc543610;
extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1);

extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, int a1)
{
    int node = a1;
    while (*fn_00541d90(node) == 0) {
        fn_00541ef0(self, 0, *fn_00541da0(node));
        int cur = node;
        node = *fn_0054c630(node);
        fn_005442d0((char*)self + 0xc, 0, cur);
        reinterpret_cast<SetIntNodeAlloc543610*>((char*)self + 0xc)->deallocate(
            reinterpret_cast<SetIntTreeNode543610::Node*>(cur), 1); // 00543610
    }
    return 0;
}

// INFERRED: object at +8 is a G3D::ReferenceCountedPointer<VertexAndPixelShader>; the callee is its private zeroPointer(), called directly on this+8.
struct fn_00540370_Object {
    char pad[8];
};

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540370(fn_00540370_Object* self, int unusedEdx)
{
    fn_00502a70((char*)self + 8, 0);
}
