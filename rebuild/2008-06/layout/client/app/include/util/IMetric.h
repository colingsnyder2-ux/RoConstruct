// IMetric.h
// Declares __declspec.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <string>

namespace RBX
{
	// INFERRED: __declspec(novtable) - CRobloxWnd's ctor 0045c730 stores each vtable once and registers no EH state for this base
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
