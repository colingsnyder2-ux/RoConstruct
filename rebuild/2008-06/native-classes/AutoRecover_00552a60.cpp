// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include /I{headers}/../../../tools/libs/g3d-6.09/source/include

// INFERRED: iterator type is an 8-byte POD; element type is a node holding a deque-like
// container at +0xc and an index at +0x24.
struct Fn552a60Iter {
    int a;
    int b;
};

// 00540630/00540660: Ogre::Quaternion(Radian, Vector3) construction wrappers
// (bodies AutoRecover_00540630.cpp / AutoRecover_00540660.cpp via fn_005426f0).
#include <OgreQuaternion.h>
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
// INFERRED: container getter - returns first dword of pointee or 0 (body AutoRecover_00402400.cpp).
extern "C" int __fastcall fn_00402400(int** self, int unusedEdx)
{
    int* p = *self;
    if (p)
        return *p;
    return 0;
}

// INFERRED: checked-iterator operator++ (element size 0x28), body AutoRecover_00542930.cpp.
struct FnCont542930 { int pad[4]; char* endPtr; };
struct FnIter542930 { void* cont; char* ptr; };
extern "C" FnIter542930* __fastcall fn_00542930(FnIter542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < ((FnCont542930*)fn_00402400((int**)self, 0))->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}
#include <OgreConvexBody.h> // ConvexBody::getPolygonCount (00546320)

// INFERRED: checked vector<T>::operator[] (body AutoRecover_00552e60.cpp): bounds-check via
// fn_00546320 (size), then return &first[index] for a 4-byte element (first at +0xc).
extern "C" int __fastcall fn_00552e60(void* self, int unusedEdx, unsigned index)
{
    struct ElemContainer { int pad0; int pad1; int pad2; unsigned* first; };
    ElemContainer* cont = (ElemContainer*)self;
    if (!(index < reinterpret_cast<Ogre::ConvexBody*>(self)->getPolygonCount()))
        _invalid_parameter_noinfo();
    return (int)(cont->first + index);
}
class Provider;
class Vector { // 00552e00: float Vector::distance(Provider*) const (registry ?distance@Vector@@QBEMPAVProvider@@@Z, server-matched)
public:
    float distance(Provider* p) const;
};
namespace G3D { const double& inf(); }

extern "C" void __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540f20(void* self, int unusedEdx, int a1);
// INFERRED: checked-iterator deref - returns the current pointer at +4 (VecIter layout {proxy, ptr}).
extern "C" char* __fastcall fn_00541180(void* self, int unusedEdx) { return *(char**)((char*)self + 4); }

// INFERRED: nearest-node search over the container at self+8 (body AutoRecover_005529b0.cpp,
// adapted to the recovered Quaternion-construction and iterator forms above).
extern "C" int __fastcall fn_005529b0(void* self, int unusedEdx, int arg)
{
    void* result = 0;
    float best = (float)G3D::inf();
    Fn552a60Iter tmp;
    Fn552a60Iter end;
    Fn552a60Iter it;
    Ogre::Vector3* axisPtr = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)self + 8 + 0x10);
    Ogre::Quaternion* q0 = new (&tmp) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>((char*)self + 8), *axisPtr);
    (void)q0;
    end = tmp;
    Ogre::Quaternion* q1 = new (&it) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)((char*)self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>((char*)self + 8));
    (void)q1;
    for (;; fn_00541160(&it, 0)) {
        if (!fn_00540f20(&it, 0, (int)&end))
            break;
        float d = reinterpret_cast<Vector*>(fn_00541180(&it, 0))->distance(reinterpret_cast<Provider*>((void*)arg)); // 00552e00
        if (best > d) {
            result = fn_00541180(&it, 0);
            best = d;
        }
    }
    return (int)result;
}
// INFERRED: vector empty() - _Myfirst (+0xc) == _Mylast (+0x10).
extern "C" inline unsigned char __fastcall fn_00552fd0(void* self, int unusedEdx)
{
    return *(void**)((char*)self + 0xc) == *(void**)((char*)self + 0x10);
}
#include <vector>
// 005467b0: std::vector<ConvexClipper<float>::Face>::_Destroy (protected; accessed via derived vec).
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; class Face { public: int v; }; }; }
struct FaceVec552ec0 : std::vector<Wml::ConvexClipper<float>::Face> {
    void destroyRange(Wml::ConvexClipper<float>::Face* f, Wml::ConvexClipper<float>::Face* l) { _Destroy(f, l); }
};
// INFERRED: std::vector<T>::pop_back with a 4-byte element ([this+0x10] is _Mylast,
// fn_00552fd0 is empty()); body AutoRecover_00552ec0.cpp.
struct PodVec4_552ec0 { int pad0; int pad1; int pad2; int pad3; char* last; };
extern "C" void __fastcall fn_00552ec0(PodVec4_552ec0* self, int unusedEdx)
{
    if (!fn_00552fd0(self, 0)) {
        reinterpret_cast<FaceVec552ec0*>(self)->destroyRange(reinterpret_cast<Wml::ConvexClipper<float>::Face*>(self->last - 4), reinterpret_cast<Wml::ConvexClipper<float>::Face*>(self->last)); // 005467b0
        self->last = self->last - 4;
    }
}
// 00546210: std::vector<Wml::ConvexClipper<float>::Vertex>::push_back (registry mangled name).
struct Node5528e0 { char pad[0xc]; char vec[0x18]; int count; };

// INFERRED: recursive insert walk over a node's vector (body AutoRecover_005528e0.cpp,
// adapted: size via ConvexBody::getPolygonCount).
extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, int a2)
{
    Node5528e0* node = (Node5528e0*)a2;
    while (1) {
        if ((int)reinterpret_cast<Ogre::ConvexBody*>(node->vec)->getPolygonCount() == node->count) {
            reinterpret_cast<std::vector<Wml::ConvexClipper<float>::Vertex>*>(node->vec)->push_back(*reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(&a1)); // 00546210
            node->count++;
            return 1;
        }
        int v = *(int*)fn_00552e60(node->vec, 0, node->count);
        Node5528e0* r = (Node5528e0*)fn_005529b0(self, 0, v);
        if (r == node) {
            node->count++;
            continue;
        }
        *(int*)fn_00552e60(node->vec, 0, node->count) = a1;
        return fn_005528e0(self, 0, v, (int)r) + 1;
    }
}

// INFERRED: iterator helpers (compare, increment, dereference), container size/back
// 004d71d0: std::_Iterator_base_aux::_Same_container (registry ?_Same_container@_Iterator_base_aux@std@@QBE_NABV12@@Z).

// INFERRED: checked-iterator operator== (body AutoRecover_00540ed0.cpp): iterator base at +0, pointer at +4.
struct CheckedIter540F20 { void* _Container; void* _Ptr; };
extern "C" bool __fastcall fn_00540ed0(CheckedIter540F20* self, int unusedEdx, const CheckedIter540F20* right)
{
    if (!((const std::_Iterator_base_aux*)self)->_Has_container() || !reinterpret_cast<const std::_Iterator_base_aux*>(self)->_Same_container(*reinterpret_cast<const std::_Iterator_base_aux*>(right))) {
        _invalid_parameter_noinfo();
    }
    return self->_Ptr == right->_Ptr;
}

// 00540f20: operator!= is !(operator==) (AutoRecover_00540f20.cpp form).
extern "C" int __fastcall fn_00540f20(void* self, int unusedEdx, int a1)
{
    return !(fn_00540ed0((CheckedIter540F20*)self, 0, (const CheckedIter540F20*)a1) & 0xFF);
}
// 00541160: ConvexHull2<float>::SortedVertex::SortedVertex() forwards to fn_00542930 (AutoRecover_00541160.cpp).
extern "C" void __fastcall fn_00541160(void* self, int unusedEdx)
{
    fn_00542930((FnIter542930*)self, 0);
}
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
extern "C" char* __fastcall fn_00541180(void* self, int unusedEdx);
#include <OgreConvexBody.h> // ConvexBody::getPolygonCount (00546320)
#include <deque>
// 00552e90: std::deque<Wml::EMesh::Edge>::back (registry mangled name; Edge layout INFERRED 4-byte).
namespace Wml { class EMesh { public: class Edge { public: int v; }; }; }

extern "C" int __fastcall fn_00552a60(char* self, int unusedEdx)
{
    int total = 0;
    Fn552a60Iter it;
    Fn552a60Iter endIt;

    Ogre::Quaternion* q1 = new (&it) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)(self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>(self + 8)); // 00540630
    (void)q1;
    for (;;) {
        Ogre::Vector3* axisPtr = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)(self + 8) + 0x10);
        Ogre::Quaternion* q2 = new (&endIt) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(self + 8), *axisPtr); // 00540660
        (void)q2;
        int e = (int)&endIt;
        if (!(unsigned char)fn_00540f20(&it, 0, e))
            break;
        reinterpret_cast<Wml::ConvexHull3<float>::Triangle*>(&it)->Wml::ConvexHull3<float>::Triangle::~Triangle(); // 005462c0 ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
        *(int*)((char*)fn_00541180(&it, 0) + 0x24) = 0;
        fn_00541160(&it, 0);
    }

    Fn552a60Iter it2;
    Fn552a60Iter endIt2;
    Ogre::Quaternion* q3 = new (&it2) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)(self + 8 + 0xc)), *reinterpret_cast<Ogre::Vector3*>(self + 8)); // 00540630
    (void)q3;
    for (;;) {
        Ogre::Vector3* axisPtr2 = (Ogre::Vector3*)*reinterpret_cast<void**>((char*)(self + 8) + 0x10);
        Ogre::Quaternion* q4 = new (&endIt2) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(self + 8), *axisPtr2); // 00540660
        (void)q4;
        int e = (int)&endIt2;
        if (!(unsigned char)fn_00540f20(&it2, 0, e))
            break;
        char* node = fn_00541180(&it2, 0);
        while (*(unsigned*)(node + 0x24) < reinterpret_cast<Ogre::ConvexBody*>(node + 0xc)->getPolygonCount()) {
            int* slot = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
            int other = *slot;
            char* found = (char*)fn_005529b0(self, 0, other);
            if (found != node) {
                int* last = (int*)&reinterpret_cast<std::deque<Wml::EMesh::Edge>*>(node + 0xc)->back(); // 00552e90
                int* dst = (int*)fn_00552e60(node + 0xc, 0, *(int*)(node + 0x24));
                *dst = *last;
                fn_00552ec0((PodVec4_552ec0*)(node + 0xc), 0);
                total += fn_005528e0(self, 0, other, (int)found);
            } else {
                *(int*)(node + 0x24) += 1;
            }
        }
        fn_00541160(&it2, 0);
    }
    return total;
}
