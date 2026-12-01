// INFERRED: identity function, returns first stack arg
extern "C" int fn_0054c630(int arg)
{
    return arg;
}

// INFERRED: returns arg + 4 (pointer to a sub-object at offset 4); target is unnamed so fixed fn_ name is used.
extern "C" char* fn_0054c640(char* self)
{
    return self + 4;
}

// INFERRED: unnamed class; callee takes 3 stack args per the convention note,
// but the target pushes only one (field at +0x18), so the others are unused here.
struct Fn54cec0Obj {
    char pad[0x18];
    int field18;
};

extern "C" char *fn_00541da0(char* self);

extern "C" int __fastcall fn_0054cec0(Fn54cec0Obj* self, int unusedEdx)
{
    // INFERRED: the callee is a plain cdecl-style call with one pushed arg and
    // caller-cleanup (add esp, 4), so it is declared separately here.
    return ((int (__cdecl*)(int))fn_00541da0)(self->field18);
}

// INFERRED: no class header was supplied, so this is a minimal local
// reconstruction of Wml::AxisAlignedBox2 with only what XMin needs.
namespace Wml {

template <class Real>
class AxisAlignedBox2 {
public:
    Real& XMin();
private:
    Real m_fXMin, m_fXMax, m_fYMin, m_fYMax;
};

template <class Real>
Real& AxisAlignedBox2<Real>::XMin()
{
    return m_fXMin;
}

// Force emission of the float instantiation of XMin.
template float& AxisAlignedBox2<float>::XMin();

}

namespace Wml {

// INFERRED: no class header was provided. The real layout is unknown, so this
// declares only what the function needs: an int member at offset 0x1c
// (likely the hull's quantity, m_iHQuantity), with padding before it.
template <class Real>
class ConvexHull2 {
public:
    int GetQuantity() const { return m_iHQuantity; }

private:
    char m_pad[0x1c];
    int m_iHQuantity;
};

template int ConvexHull2<float>::GetQuantity() const;

} // namespace Wml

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
