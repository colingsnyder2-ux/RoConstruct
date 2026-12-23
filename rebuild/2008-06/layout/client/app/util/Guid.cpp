// =============================================================================
// Guid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Guid.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/Guid.h"
#include <windows.h>
#include <objbase.h>
#include <boost/thread/once.hpp>
#include <algorithm>
#include <stdio.h>

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();
namespace RBX
{
	void makeGuidString(std::string& result)
	{
		GUID guid;
		CoCreateGuid(&guid);
		wchar_t wide[64] = {0};
		StringFromGUID2(guid, wide, 64);
		char ansi[64];
		WideCharToMultiByte(0, 0, wide, 64, ansi, 64, 0, 0);
		result = ansi;
	}
	void Guid::generateGUID(std::string& result)
	{
		makeGuidString(result);
		result = "RBX" + result;
		result.erase(40, 1);
		result.erase(27, 1);
		result.erase(22, 1);
		result.erase(17, 1);
		result.erase(12, 1);
		result.erase(3, 1);
	}
	const Name& Guid::getLocalScope()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		return *localScope;
	}
	Guid::Guid()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

	int Guid::compare(const Guid* a0, const Guid* a1, const Guid* b0, const Guid* b1)
	{
		int a = compare(a0, a1);
		int b = compare(b0, b1);
		const Guid* worseA = a == 1 ? a0 : a1;
		int order = compare(worseA, b == 1 ? b0 : b1);

		if (order != -1) {
			if (order != 0) {
				return order == 1;
			}

			const Guid* betterA = a == 1 ? a1 : a0;

			return compare(betterA, b == 1 ? b1 : b0);
		}

		return -1;
	}

	int Guid::compare(const Guid* a, const Guid* b)
	{
		Name* x = a ? const_cast<Name*>(a->data.scope) : 0;
		Name* y = b ? const_cast<Name*>(b->data.scope) : 0;
		int r = Name::compare(*x, *y);
		switch (r)
		{
			case -1:
			return -1;
			case 0:
			{
				int i = a ? a->data.index : 0;
				int j = b ? b->data.index : 0;
				if (i > j)
					return 1;
				return i < j ? -1 : 0;
			}
			default:
			return r == 1;
		}
	}
}

#define _CRT_SECURE_NO_DEPRECATE

namespace RBX
{
	std::string Guid::readableString(int scopeLength) const
	{
		return this->data.readableString(4);
	}
}
