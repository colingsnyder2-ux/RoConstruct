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
// Still referenced by a dead caller in v8kernel/Pair.cpp.
// INFERRED: the CRT header in this toolchain does not declare this, so declare it here.
// The call goes through an import-table slot, hence dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator== (iterator base at +0, pointer at +4).
struct CheckedIter
{
	void* _Container; // +0 (iterator base / proxy)
	void* _Ptr;       // +4
};

// INFERRED: the disassembly pushes no stack args to this callee, so it is declared with none
// instead of the two stack args suggested; it returns a bool in al.
// std::_Iterator_base_aux::_Same_container(const _Iterator_base_aux&) const
