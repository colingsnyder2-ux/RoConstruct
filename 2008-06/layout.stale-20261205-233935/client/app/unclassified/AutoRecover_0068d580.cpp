// =============================================================================
// AutoRecover_0068d580.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068d580.cpp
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

namespace Ogre { class Light; }

namespace std
{
// INFERRED: VS2008 <algorithm> random-access _Rotate, defined here so the symbol is emitted
template<class _RanIt, class _Diff, class _Ty>
void _Rotate(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Diff *, _Ty *)
{
    _Diff _Shift = _Mid - _First;
    _Diff _Count = _Last - _First;
    for (_Diff _Factor = _Shift; _Factor != 0; )
    {
        _Diff _Tmp = _Count % _Factor;
        _Count = _Factor;
        _Factor = _Tmp;
    }

    if (_Count < _Last - _First)
        for (; 0 < _Count; --_Count)
        {
            _RanIt _Hole = _First + _Count;
            _RanIt _Next = _Hole;
            _Ty _Holeval = *_Hole;
            _RanIt _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            while (_Next1 != _Hole)
            {
                *_Next = *_Next1;
                _Next = _Next1;
                _Diff _Left = _Last - _Next1;
                _Next1 = _Shift < _Left ? _Next1 + _Shift : _First + (_Shift - _Left);
            }
            *_Next = _Holeval;
        }
}

template void _Rotate<Ogre::Light **, int, Ogre::Light *>(Ogre::Light **, Ogre::Light **, Ogre::Light **, int *, Ogre::Light **);
}
