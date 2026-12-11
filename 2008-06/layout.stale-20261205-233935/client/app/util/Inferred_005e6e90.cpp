// =============================================================================
// Inferred_005e6e90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Inferred_005e6e90.cpp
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

// INFERRED: sub_005e6e90 (placeholder name for 005e6e90 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <algorithm>
#include <utility>
#include <GLG3D/PosedModel.h>
#include "util/Name.h"

typedef G3D::ReferenceCountedPointer<G3D::PosedModel2D> PosedModel2DRef_t;
typedef bool (__cdecl *PosedModel2DPred_t)(const PosedModel2DRef_t&, const PosedModel2DRef_t&);

void __cdecl sub_005e6e90(PosedModel2DRef_t* _First, PosedModel2DRef_t* _Last, int _Ideal, PosedModel2DPred_t _Pred)
{
	int _Count;
	for (; 32 < (_Count = (int)(_Last - _First)) && 0 < _Ideal; )
	{
		std::pair<PosedModel2DRef_t*, PosedModel2DRef_t*> _Mid = std::_Unguarded_partition(_First, _Last, _Pred);
		_Ideal /= 2, _Ideal += _Ideal / 2;

		if (_Mid.first - _First < _Last - _Mid.second)
		{
			sub_005e6e90(_First, _Mid.first, _Ideal, _Pred);
			_First = _Mid.second;
		}
		else
		{
			sub_005e6e90(_Mid.second, _Last, _Ideal, _Pred);
			_Last = _Mid.first;
		}
	}

	if (32 < _Count)
	{
		std::make_heap(_First, _Last, _Pred);
		std::sort_heap(_First, _Last, _Pred);
	}
	else if (1 < _Count)
	{
		std::_Insertion_sort(_First, _Last, _Pred);
	}
}
