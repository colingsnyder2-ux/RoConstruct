// Backpack.h
// Declares Backpack.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include "script/Script.h"
#include "v8datamodel/Hopper.h"

namespace RBX
{
	extern const char sBackpack[];
	class Backpack : public RBX::DescribedCreatable<Backpack, Hopper, sBackpack>,
					 public IScriptOwner
	{
	private:
		virtual IScriptOwner* scriptShouldRun(Script* script);   // 005d18e0 (not attempted)
	public:
		Backpack();                                               // 005d1a80
	};
}
