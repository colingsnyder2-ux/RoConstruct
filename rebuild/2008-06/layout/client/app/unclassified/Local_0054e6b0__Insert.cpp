// =============================================================================
// Local_0054e6b0__Insert.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Local_0054e6b0__Insert.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <stdexcept>

// INFERRED: std::_Tree (VC9) layout: _Myhead at +0x18, _Mysize at +0x1c
struct Local_0054e6b0
{
    char pad[0x18];
    void* _Myhead;
    unsigned int _Mysize;
    // INFERRED: member form to force __thiscall (ecx-only) entry and EH prologue
    void* _Insert(void* result, bool _Addleft, void* _Wherenode, const void* _Val);
};

// INFERRED: max_size()
extern "C" unsigned int __fastcall fn_0054f980(Local_0054e6b0* self);
// INFERRED: _Buynode(_Larg, _Parg, _Rarg, _Val, _Carg)
extern "C" void* __fastcall fn_0054fb80(
    Local_0054e6b0* self,
    int unusedEdx,
    void* larg,
    void* parg,
    void* rarg,
    const void* val,
    char carg);
// INFERRED: _Root()
extern "C" void** __fastcall fn_005423f0(Local_0054e6b0* self);
// INFERRED: _Lmost() (ICF-folded with set<int> _Lmost)
extern "C" void** __fastcall fn_005508e0(Local_0054e6b0* self);
// INFERRED: _Rmost()
extern "C" void** __fastcall fn_0054cec0(Local_0054e6b0* self);
// INFERRED: static _Left / _Right / _Parent / _Color (cdecl, caller cleans)
extern "C" void** __cdecl fn_0054c630(void* node);
extern "C" void** __cdecl fn_00541da0(void* node);
extern "C" void** __cdecl fn_0054c640(void* node);
extern "C" char* __cdecl fn_0054c5f0(void* node);
// INFERRED: _Lrotate / _Rrotate
extern "C" void __fastcall fn_0054cd10(Local_0054e6b0* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_0054cee0(Local_0054e6b0* self, int unusedEdx, void* node);
// INFERRED: iterator(_Nodeptr, const _Myt*) constructor (ICF-folded)
extern "C" void* __fastcall fn_0054e320(void* it, int unusedEdx, void* node, Local_0054e6b0* tree);

// INFERRED: original vendor TU was built /Od; keep this function unoptimized
#pragma optimize("", off)

// INFERRED: std::_Tree<...>::_Insert(bool _Addleft, _Nodeptr _Wherenode, const value_type& _Val)
void* Local_0054e6b0::_Insert(void* result, bool _Addleft, void* _Wherenode, const void* _Val)
{
    if (fn_0054f980(this) - 1 <= this->_Mysize)
        throw std::length_error("map/set<T> too long");

    void* _Newnode = ((void*(__thiscall*)(void*,void*,void*,void*,const void*,char))fn_0054fb80)(
        this,
        this->_Myhead,
        _Wherenode,
        this->_Myhead,
        _Val,
        0);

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

    for (void* _Pnode = _Newnode; *fn_0054c5f0(*fn_0054c640(_Pnode)) == 0; )
    {
        if (*fn_0054c640(_Pnode) == *fn_0054c630(*fn_0054c640(*fn_0054c640(_Pnode))))
        {
            _Wherenode = *fn_00541da0(*fn_0054c640(*fn_0054c640(_Pnode)));
            if (*fn_0054c5f0(_Wherenode) == 0)
            {
                *fn_0054c5f0(*fn_0054c640(_Pnode)) = 1;
                *fn_0054c5f0(_Wherenode) = 1;
                *fn_0054c5f0(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                _Pnode = *fn_0054c640(*fn_0054c640(_Pnode));
            }
            else
            {
                if (_Pnode == *fn_00541da0(*fn_0054c640(_Pnode)))
                {
                    _Pnode = *fn_0054c640(_Pnode);
                    ((void(__thiscall*)(void*,void*))fn_0054cd10)(this, _Pnode);
                }
                *fn_0054c5f0(*fn_0054c640(_Pnode)) = 1;
                *fn_0054c5f0(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                ((void(__thiscall*)(void*,void*))fn_0054cee0)(this, *fn_0054c640(*fn_0054c640(_Pnode)));
            }
        }
        else
        {
            _Wherenode = *fn_0054c630(*fn_0054c640(*fn_0054c640(_Pnode)));
            if (*fn_0054c5f0(_Wherenode) == 0)
            {
                *fn_0054c5f0(*fn_0054c640(_Pnode)) = 1;
                *fn_0054c5f0(_Wherenode) = 1;
                *fn_0054c5f0(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                _Pnode = *fn_0054c640(*fn_0054c640(_Pnode));
            }
            else
            {
                if (_Pnode == *fn_0054c630(*fn_0054c640(_Pnode)))
                {
                    _Pnode = *fn_0054c640(_Pnode);
                    ((void(__thiscall*)(void*,void*))fn_0054cee0)(this, _Pnode);
                }
                *fn_0054c5f0(*fn_0054c640(_Pnode)) = 1;
                *fn_0054c5f0(*fn_0054c640(*fn_0054c640(_Pnode))) = 0;
                ((void(__thiscall*)(void*,void*))fn_0054cd10)(this, *fn_0054c640(*fn_0054c640(_Pnode)));
            }
        }
    }

    *fn_0054c5f0(*fn_005423f0(this)) = 1;
    ((void*(__thiscall*)(void*,void*,void*))fn_0054e320)(result, _Newnode, this);
    return result;
}

#pragma optimize("", on)
