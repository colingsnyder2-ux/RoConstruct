// =============================================================================
// Debug.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Debug.h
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
#include <ostream>

namespace RBX
{
	class __declspec(novtable) Debugable
	{
	public:
		enum AssertAction
		{
			CrashOnAssert,
			IgnoreAssert
		};

	public:
		static AssertAction assertAction;
		static bool validatingDebug;

	public:
		virtual void dump(std::ostream& stream);

	public:
		static void forceBadTypeId();
		// INFERRED: RBXCRASH is inlined at every use in the 2008 exe (004282ea, 0042881f, 005aa635); no standalone function exists.
		static __forceinline void doCrash() { int* badPtr1 = (int*)0; int* badPtr2 = (int*)4; *badPtr1 = *badPtr2; }
		static void dump(void*, std::ostream& stream);
	};
}

#define SCOPED(expr) do \
	{ \
		expr; \
	} \
	while (0)
#if defined(_DEBUG) || defined(_RELEASEASSERT)
#define RBXASSERT(expr) SCOPED( if ( RBX::Debugable::assertAction == RBX::Debugable::CrashOnAssert ) if ( !(expr) ) RBX::Debugable::doCrash(); )
#else
#define RBXASSERT(expr)
#endif

#define RBXCRASH() { int* badPtr1 = (int*)0; int* badPtr2 = (int*)4; *badPtr1 = *badPtr2; }

template <typename To, typename From>
To rbx_static_cast(From u)
{
	RBXASSERT(dynamic_cast<To>(u) == u);
	return static_cast<To>(u);
}
