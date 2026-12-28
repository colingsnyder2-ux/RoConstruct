// IControllable.h
// Declares __declspec.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

namespace RBX
{
	class __declspec(novtable) IControllable
	{
	public:
		IControllable()
		{
		}
		virtual ~IControllable()
		{
		}

	public:
		virtual bool isControllable() const = 0;
	};
}
