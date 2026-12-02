// =============================================================================
// IndexArray.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/IndexArray.h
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
#include <G3D/Array.h>
#include <boost/noncopyable.hpp>
#include "util/Debug.h"

namespace RBX
{
	template <typename tInstance, int& (tInstance::*getIndex)()>
	class IndexArray : public boost::noncopyable
	{
	private:
		G3D::Array<tInstance*> array;

	private:
		int& indexOf(tInstance* instance) const
		{
			return (instance->*getIndex)();
		}

	public:
		void fastAppend(tInstance* item)
		{
			RBXASSERT(item);
			RBXASSERT(indexOf(item) == -1);
			indexOf(item) = array.size();
			array.append(item);
		}

		void fastRemove(tInstance* item)
		{
			RBXASSERT(array.find(item) != array.end());

			int removeIndex = indexOf(item);
			RBXASSERT(removeIndex >= 0);
			RBXASSERT(array[removeIndex] == item);

			// this does something similar to G3D::Array<>::fastRemove
			tInstance* movedItem = array[size() - 1];
			array[removeIndex] = movedItem;
			indexOf(movedItem) = removeIndex;
			array.resize(array.size() - 1, false);

			indexOf(item) = -1;
		}

		bool fastContains(tInstance* item) const;

		const G3D::Array<tInstance*>& underlyingArray() const
		{
			return array;
		}

		tInstance* operator[](G3D::uint32 index) const
		{ 
			RBXASSERT(indexOf(array[index]) == index);
			return array[index]; 
		}

		tInstance* operator[](int index) const
		{ 
			RBXASSERT(indexOf(array[index]) == index);
			return array[index]; 
		}

		tInstance* operator[](G3D::uint32 index)
		{ 
			RBXASSERT(indexOf(array[index]) == index);
			return array[index]; 
		}

		tInstance* operator[](int index)
		{ 
			RBXASSERT(indexOf(array[index]) == index);
			return array[index]; 
		}

		int size() const
		{
			return array.size();
		}
	};
}
