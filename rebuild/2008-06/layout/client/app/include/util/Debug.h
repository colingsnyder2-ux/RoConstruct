// Debug.h
// Declares Debugable, AssertAction, and RBXASSERT macros.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
// INFERRED: the empty loop, not nothing: LocalBackpack::removeBackpackItem 005fbc80 saves its registers as if one follows the search loop.
#define RBXASSERT(expr) SCOPED()
#endif

#define RBXCRASH() { int* badPtr1 = (int*)0; int* badPtr2 = (int*)4; *badPtr1 = *badPtr2; }

template <typename To, typename From>
To rbx_static_cast(From u)
{
	RBXASSERT(dynamic_cast<To>(u) == u);
	return static_cast<To>(u);
}
