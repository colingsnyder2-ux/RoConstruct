// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Log.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include <afxwin.h>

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

// Not linked itself; emits the CNoTrackObject RTTI this object provides (008a7894).
void emitCNoTrackObject()
{
	CComCtlWrapper w;
}
