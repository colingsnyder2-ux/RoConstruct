// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the original unit was built with fast floating-point semantics
// (fcomp against memory, swaps without a stack temporary). These pragmas
// give /fp:fast behaviour for this file.
#pragma float_control(except, off)
#pragma float_control(precise, off)
#include <algorithm>
#include <utility>
#include <stdlib.h>

// INFERRED: func_00678880 is std::_Median(first, mid, last) on float*; the
// 7-arg signature in the prompt is replaced by the 3 args the call site pushes.
extern "C" int fn_00678880(float* a, float* b, float* c);

// INFERRED: this is VS2008 std::_Unguarded_partition<float*>. The pair is
// returned through a hidden first pointer argument (out), then _First, _Last.
extern "C" void fn_006789e0(std::pair<float*, float*>* out, float* _First, float* _Last)
{
    float* _Mid = _First + (_Last - _First) / 2;
    fn_00678880(_First, _Mid, _Last - 1);
    float* _Pfirst = _Mid;
    float* _Plast = _Pfirst + 1;

    while (_First < _Pfirst
        && !(*(_Pfirst - 1) < *_Pfirst)
        && !(*_Pfirst < *(_Pfirst - 1)))
        --_Pfirst;
    while (_Plast < _Last
        && !(*_Plast < *_Pfirst)
        && !(*_Pfirst < *_Plast))
        ++_Plast;

    float* _Gfirst = _Plast;
    float* _Glast = _Pfirst;

    for (;;)
    {
        for (; _Gfirst < _Last; ++_Gfirst)
        {
            if (*_Pfirst < *_Gfirst)
                ;
            else if (*_Gfirst < *_Pfirst)
                break;
            else
                std::iter_swap(_Plast++, _Gfirst);
        }
        for (; _First < _Glast; --_Glast)
        {
            if (*(_Glast - 1) < *_Pfirst)
                ;
            else if (*_Pfirst < *(_Glast - 1))
                break;
            else
                std::iter_swap(--_Pfirst, _Glast - 1);
        }
        if (_Glast == _First && _Gfirst == _Last)
        {
            out->first = _Pfirst;
            out->second = _Plast;
            return;
        }

        if (_Glast == _First)
        {
            if (_Plast != _Gfirst)
                std::iter_swap(_Pfirst, _Plast);
            ++_Plast;
            std::iter_swap(_Pfirst++, _Gfirst++);
        }
        else if (_Gfirst == _Last)
        {
            if (--_Glast != --_Pfirst)
                std::iter_swap(_Glast, _Pfirst);
            std::iter_swap(_Pfirst, --_Plast);
        }
        else
            std::iter_swap(_Gfirst++, --_Glast);
    }
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct T;
typedef T* E;

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: layout of the checked std::vector<T*> (secure-SCL iterators hold container ptr + element ptr)
struct VecLayout {
    VecLayout* cont;   // +0x00 : container proxy / self reference used by checked iterators
    int pad[2];        // +0x04
    E* first;          // +0x0c
    E* last;           // +0x10
};

struct IterLayout {
    VecLayout* cont;
    E* ptr;
};

// INFERRED: std::vector<T*>::insert(const_iterator where, const value_type& val)
// returning an 8-byte checked iterator through a hidden return pointer; the
// inner insert(where, 1, val) (_Insert_n) is the out-of-line fn_004c7a90.
extern "C" IterLayout* __fastcall fn_00679120(VecLayout* self, int unusedEdx,
                                              IterLayout* ret,
                                              VecLayout* whereCont,
                                              E* wherePtr,
                                              const E* val)
{
    E* first = self->first;
    E* last = self->last;
    int off;
    if ((((char*)last - (char*)first) & 0xfffffffc) == 0) {
        off = 0;
    } else {
        if (first > last)
            _invalid_parameter_noinfo();
        if (!whereCont || whereCont != self->cont)
            _invalid_parameter_noinfo();
        off = (int)((char*)wherePtr - (char*)first) >> 2;
    }

    fn_004c7a90(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

    E* nfirst = self->first;
    if (nfirst > self->last)
        _invalid_parameter_noinfo();
    VecLayout* cont = self->cont;
    VecLayout* c = cont;
    if (!c)
        _invalid_parameter_noinfo();
    E* p = nfirst + off;
    if (p > c->last || p < (c ? c->first : ((VecLayout*)0)->first))
        _invalid_parameter_noinfo();

    ret->ptr = p;
    ret->cont = cont;
    return ret;
}
