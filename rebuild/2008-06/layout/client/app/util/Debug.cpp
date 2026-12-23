// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Debug.h"
#include <typeinfo>
#include <string>
#include <fstream>
#include "util/Log.h"

namespace RBX
{
void Debugable::dump(std::ostream& stream) {
    const std::type_info& type = typeid(*this);
    stream << type.name();
}
}

namespace RBX
{
	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                    // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information;               // INFERRED: address unknown, zero-initialised
}
