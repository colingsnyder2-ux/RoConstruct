// IMetric.h
// Declares IMetric interface for render/simulation statistics queries.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>

namespace RBX
{
	// INFERRED: __declspec(novtable) - CRobloxWnd's ctor 0045c730 stores each vtable once and registers no EH state for this base
	// (EH states 5/6/0xa and ~CRobloxWnd 0045fbe0 states 9..0 match only without the base-constructor vtable store).
	// Only CRobloxWnd derives from it; DataModel merely forward-declares it.
	class __declspec(novtable) IMetric
	{
	public:
		IMetric()
		{
		}
		virtual ~IMetric()
		{
		}
	public:
		virtual std::string getMetric(const std::string&) const = 0;
	};
}
