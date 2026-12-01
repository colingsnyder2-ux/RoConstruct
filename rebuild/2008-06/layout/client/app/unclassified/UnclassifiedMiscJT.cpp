// =============================================================================
// AutoRecover_006789e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006789e0.cpp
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

// INFERRED: the original unit was built with fast floating-point semantics
#pragma float_control(except, off)
#pragma float_control(precise, off)
#include <algorithm>
#include <utility>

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
