// INFERRED: no class header was provided, so the types are minimal local stand-ins.
// The target returns a G3D::ReferenceCountedPointer<Texture> by value. The single
// stack argument is the hidden return slot, and the function returns that pointer in eax.
namespace G3D {
    class Texture;
    template <class T>
    class ReferenceCountedPointer {
    public:
        T* m_pointer;
        void* m_rc;
    };
}

struct TextureHolder; // INFERRED: owner class, holds the texture pointer at +0x28

typedef G3D::ReferenceCountedPointer<G3D::Texture> TexturePtr;

// ??0?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@QAE@ABV01@@Z (copy constructor)
extern "C" TexturePtr* __fastcall fn_004f0820(TexturePtr* self, int unusedEdx, const TexturePtr* other);

extern "C" TexturePtr* __fastcall fn_005526e0(TextureHolder* self, int unusedEdx, TexturePtr* out)
{
    fn_004f0820(out, 0, reinterpret_cast<const TexturePtr*>(reinterpret_cast<char*>(self) + 0x28));
    return out;
}

// INFERRED: no Wml headers were provided, so Box2 and Vector2 are declared minimally here.
// The layout follows Wild Magic's Box2: center, two axes, then two extents. With doubles
// that puts m_afExtent at offset 0x30, matching the disassembly's "add eax, 0x30".

namespace Wml {

template <class Real>
struct Vector2 {
    Real m_afTuple[2];
};

template <class Real>
class Box2 {
public:
    const Real* Extents() const;

protected:
    Vector2<Real> m_kCenter;
    Vector2<Real> m_akAxis[2];
    Real m_afExtent[2];
};

template <class Real>
const Real* Box2<Real>::Extents() const
{
    return m_afExtent;
}

template class Box2<double>;

} // namespace Wml

// 0058a310 ?_Buynode@?$_Tree@V?$_Tmap_traits@PAVInstance@RBX@@UHistoryItem@2@U?$less@PAVInstance@RBX@@@std@@V?$allocator@: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/HistoryRecord.h"
#include "util/Object.h"

template class std::_Tree<std::_Tmap_traits<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >,0> >;

// INFERRED: MSVCR90 import, called through [0x802890]; not declared by the headers available here
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked-iterator layout {container proxy, node}; std::map<InstanceHandle,int> with _SECURE_SCL
struct Node { Node* left; Node* parent; Node* right; };
struct Iter { void* cont; Node* ptr; };
struct Tree {
    void* proxy;       // +0
    int pad[5];        // +4..+17
    Node* head;        // +0x18
    int size;          // +0x1c
};

extern "C" void __fastcall fn_00414370(Tree* self, int unusedEdx, Node* where);
extern "C" void __fastcall fn_005b7250(Iter* self);
extern "C" Iter* __fastcall fn_00413d70(Tree* self, int unusedEdx, Iter* ret, void* cont, Node* node);

extern "C" Iter* __fastcall fn_00414510(Tree* self, int unusedEdx, Iter* ret,
                                        void* fcont, Node* fnode, void* lcont, Node* lnode)
{
    Iter first = { fcont, fnode };
    Node* head = self->head->left;
    if (!first.cont || first.cont != self->proxy)
        _invalid_parameter_noinfo();
    if (first.ptr == head) {
        Node* h = self->head;
        if (!lcont || lcont != self->proxy)
            _invalid_parameter_noinfo();
        if (lnode == h) {
            fn_00414370(self, 0, self->head->parent);
            self->head->parent = self->head;
            self->size = 0;
            self->head->left = self->head;
            self->head->right = self->head;
            ret->ptr = self->head->left;
            ret->cont = self->proxy;
            return ret;
        }
    }
    for (;;) {
        if (!first.cont || first.cont != lcont)
            _invalid_parameter_noinfo();
        if (first.ptr == lnode)
            break;
        Iter where = first;
        fn_005b7250(&first);
        Iter tmp;
        fn_00413d70(self, 0, &tmp, where.cont, where.ptr);
    }
    ret->cont = self->proxy;
    ret->ptr = lnode;
    return ret;
}

// INFERRED: no class headers were provided, so the layout is reconstructed from the disassembly offsets.
// Unwind state numbers and exact byte output have not been checked against the original.

struct type_info;

struct GraphicsModeDesc {
    void* vtbl;          // 0x00 (set after the EnumDescriptor base ctor)
    char  base[0x2c];    // EnumDescriptor base remainder
    char  mapA[0x20];    // 0x30 std::map-like tree
    char  mapB[0x20];    // 0x50 std::map-like tree
    char  lists[5][0x18];// 0x70, 0x88, 0xa0, 0xb8, 0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const type_info* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00815ed4[];     // vtable
extern "C" const type_info g_00931434; // INFERRED: typeid(GraphicsMode)

// INFERRED: 5 small list-like members, each with a 4-byte sentinel node pointing back at the owner
static inline void initList(char* p)
{
    int* node = (int*)fn_006a0920(4);
    int* head;
    if (node != 0) {
        *node = (int)p;
        head = node;
    } else {
        head = 0;
    }
    int* L = (int*)p;
    L[0]  = (int)head;
    L[3]  = 0;
    L[4]  = 0;
    L[5]  = 0;
}

extern "C" GraphicsModeDesc* __fastcall fn_004471e0(GraphicsModeDesc* self, int unusedEdx)
{
    char t1, t2;
    fn_0056c590(self, 0, "GraphicsMode", &g_00931434);
    self->vtbl = g_00815ed4;
    fn_00446110(self->mapA, 0, &t2, &t1);
    fn_00446110(self->mapB, 0, &t2, &t1);
    for (int i = 0; i < 5; ++i)
        initList(self->lists[i]);
    fn_0064d530(self, 0, 1, "Automatic");
    fn_0064d530(self, 0, 2, "OpenGL stable");
    fn_0064d530(self, 0, 3, "Direct3D experimental");
    fn_0064d530(self, 0, 4, "OpenGL experimental");
    fn_0064d530(self, 0, 5, "No Graphics");
    return self;
}

// INFERRED: callee is Ogre::Quaternion(const Radian&, const Vector3&); no native def, declared as fn_ extern.
// INFERRED: self+0xc holds a pointer to the Radian; self itself is the axis Vector3.
struct Fn540630Self {
    int pad[3];
    void* radian; // +0xc
};

extern "C" void* __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);

extern "C" void* __fastcall fn_00540630(Fn540630Self* self, int unusedEdx, void* out)
{
    fn_005426f0(out, 0, self->radian, self);
    return out;
}
