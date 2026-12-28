// IMetric.h
// Declares __declspec.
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
// 2008-06 native header port of rbxgs App/include/util/IMetric.h (2007 text). Kept only because every dependent exact native unit
// compiles to an identical object with it in native-headers (proof: work/donorfree-route/header_port_proof.json).
