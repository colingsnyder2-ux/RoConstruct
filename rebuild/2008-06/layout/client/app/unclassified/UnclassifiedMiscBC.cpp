#include <string>
#include <stdexcept>

// INFERRED: std::_Tree (VC9) layout: _Myhead at +0x18, _Mysize at +0x1c
struct Local_0054f3f0
{
    char pad[0x18];
    void* _Myhead;
    unsigned int _Mysize;
    void* _Insert(void* result, bool _Addleft, void* _Wherenode, const void* _Val);
};

// INFERRED: max_size()
extern "C" unsigned int __fastcall fn_00543650(Local_0054f3f0* self);
// INFERRED: _Buynode(_Larg, _Parg, _Rarg, _Val, _Carg)
extern "C" void* __fastcall fn_00550a30(Local_0054f3f0* self, int unusedEdx, void* larg, void* parg, void* rarg, const void* val, char carg);
// INFERRED: _Root()
extern "C" void** __fastcall fn_005423f0(Local_0054f3f0* self);
// INFERRED: _Lmost() (ICF-folded with set<int> _Lmost)
extern "C" void** __fastcall fn_005508e0(Local_0054f3f0* self);
// INFERRED: _Rmost()
extern "C" void** __fastcall fn_0054cec0(Local_0054f3f0* self);
// INFERRED: static _Left / _Right / _Parent / _Color (cdecl, caller cleans)
extern "C" void** __cdecl fn_0054c630(void* node);
extern "C" void** __cdecl fn_00541da0(void* node);
extern "C" void** __cdecl fn_0054c640(void* node);
extern "C" char* __cdecl fn_00543630(void* node);
// INFERRED: _Lrotate / _Rrotate
extern "C" void __fastcall fn_00550900(Local_0054f3f0* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_00544070(Local_0054f3f0* self, int unusedEdx, void* node);
// INFERRED: iterator(_Nodeptr, const _Myt*) constructor (ICF-folded)
extern "C" void* __fastcall fn_0054e320(void* it, int unusedEdx, void* node, Local_0054f3f0* tree);

// INFERRED: original vendor TU was built /Od; keep this function unoptimized
#pragma optimize("", off)

// INFERRED: std::_Tree<...>::_Insert(bool _Addleft, _Nodeptr _Wherenode, const value_type& _Val)
void* Local_0054f3f0::_Insert(void* result, bool _Addleft, void* _Wherenode, const void* _Val)
{
    if (fn_00543650(this) - 1 <= this->_Mysize)
        throw std::length_error("map/set<T> too long");

    void* _Newnode = ((void*(__thiscall*)(void*,void*,void*,void*,const void*,char))fn_00550a30)(this, this->_Myhead, _Wherenode, this->_Myhead, _Val, 0);

    ++this->_Mysize;
    if (_Wherenode == this->_Myhead)
    {
        *fn_005423f0(this) = _Newnode;
        *fn_005508e0(this) = _Newnode;
        *fn_0054cec0(this) = _Newnode;
    }
    else if (_Addleft)
    {
        *fn_0054c630(_Wherenode) = _Newnode;
        if (_Wherenode == *fn_005508e0(this))
            *fn_005508e0(this) = _Newnode;
    }
    else
    {
        *fn_00541da0(_Wherenode) = _Newnode;
        if (_Wherenode == *fn_0054cec0(this))
            *fn_0054cec0(this) = _Newnode;
    }

    for (void* _Pnode = _Newnode; *fn_00543630(*fn_0054c640(_Pnode)) == 0; )
    {
        if (*fn_0054c640(_Pnode) == *fn_0054c630(*fn_0054c640(*fn_0054c640(_Pnode))))
        {
            _Wherenode = *fn_00541da0(*fn_0054c640(*fn_0054c640(_Pnode)));
            if (*fn_00543630(_Wherenode) == 0)
            {
                *fn_00543630(*fn_0054c640(_Pnode)) = 1;
                *fn_00543630(_Wherenode) = 1;
                *fn_00543630(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                _Pnode = *fn_0054c640(*fn_0054c640(_Pnode));
            }
            else
            {
                if (_Pnode == *fn_00541da0(*fn_0054c640(_Pnode)))
                {
                    _Pnode = *fn_0054c640(_Pnode);
                    ((void(__thiscall*)(void*,void*))fn_00550900)(this, _Pnode);
                }
                *fn_00543630(*fn_0054c640(_Pnode)) = 1;
                *fn_00543630(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                ((void(__thiscall*)(void*,void*))fn_00544070)(this, *fn_0054c640(*fn_0054c640(_Pnode)));
            }
        }
        else
        {
            _Wherenode = *fn_0054c630(*fn_0054c640(*fn_0054c640(_Pnode)));
            if (*fn_00543630(_Wherenode) == 0)
            {
                *fn_00543630(*fn_0054c640(_Pnode)) = 1;
                *fn_00543630(_Wherenode) = 1;
                *fn_00543630(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                _Pnode = *fn_0054c640(*fn_0054c640(_Pnode));
            }
            else
            {
                if (_Pnode == *fn_0054c630(*fn_0054c640(_Pnode)))
                {
                    _Pnode = *fn_0054c640(_Pnode);
                    ((void(__thiscall*)(void*,void*))fn_00544070)(this, _Pnode);
                }
                *fn_00543630(*fn_0054c640(_Pnode)) = 1;
                *fn_00543630(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                ((void(__thiscall*)(void*,void*))fn_00550900)(this, *fn_0054c640(*fn_0054c640(_Pnode)));
            }
        }
    }

    *fn_00543630(*fn_005423f0(this)) = 1;
    ((void*(__thiscall*)(void*,void*,void*))fn_0054e320)(result, _Newnode, this);
    return result;
}

#pragma optimize("", on)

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

// Derived std::logic_error-style exception ctor: base ctor, then store derived vtable.
struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg
extern "C" LogicErrorDerived* __fastcall fn_00402420(LogicErrorDerived* self, int unusedEdx, const void* msg);

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

extern "C" LogicErrorDerived* __fastcall fn_004024a0(LogicErrorDerived* self, int unusedEdx, const void* msg)
{
    fn_00402420(self, 0, msg);
    *(const void**)self = g_0080b128;
    return self;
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
