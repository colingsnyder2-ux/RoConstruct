// =============================================================================
// StlExtra.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/StlExtra.h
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

#pragma once
#include <vector>
#include <util/debug.h>

namespace RBX
{
	template<typename T> void fastRemoveIndex(std::vector<T>& vec, unsigned int index)
	{
		RBXASSERT(index < vec.size());
		RBXASSERT(!vec.empty());
		RBXASSERT(vec.size() < 32);
		size_t newSize = vec.size()-1;
		if (index < newSize)
		{
			vec[index] = vec.back();
		}
		vec.resize(newSize);
	}

	template<typename T> unsigned int fastRemoveShort(std::vector<T>& vec, T const& item)
	{
		std::vector<T>::iterator iter = std::find(vec.begin(), vec.end(), item);
		unsigned int answer = (unsigned int)std::distance(vec.begin(),iter);
		RBXASSERT(vec[answer] == item);
		RBXASSERT(iter != vec.end());
		RBXASSERT(vec.size() < 32);
		std::vector<T>::iterator vecEnd = vec.end();
		vecEnd--;
		RBXASSERT(*vecEnd == *(vec.end()-1)); //useless check, in 2013 this either got removed or optimized out
		if (iter != vecEnd) {
			*iter = *vecEnd;
		}
		vec.resize(vec.size()-1);
		return answer;
	}
}