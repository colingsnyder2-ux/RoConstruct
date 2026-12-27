// Debug.cpp
// Debug dump of an object's type name, plus global assert and log severity settings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Log.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"

namespace RBX
{
	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised
}
