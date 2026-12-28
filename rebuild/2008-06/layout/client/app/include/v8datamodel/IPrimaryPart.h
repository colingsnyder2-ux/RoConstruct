// IPrimaryPart.h
// Declares __declspec.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

namespace RBX
{
	class PartInstance;
	class __declspec(novtable) IPrimaryPart
	{
	public:
		virtual PartInstance* getPrimaryPart() = 0;
		virtual const PartInstance* getPrimaryPartConst() const = 0;
	};
}
