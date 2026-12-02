// =============================================================================
// V8treeMiscR.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/V8treeMiscR.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 2008-06 native (inactive): the settings dump CRobloxApp::initializeSettings ends with, 0044c620 (OpenRBX Roblox.cpp
// FUN_004500e0): log "GlobalSettings ---", visit every child writing "\t<name>" and each string-valued property as
// "\t\t<category>.<name>: <value>" (callback 0044c4d0, property helper inlined), then "End GlobalSettings ---".
// The exe symbol is unknown (nativeLogGlobalSettings stands in for it).
#undef _RELEASEASSERT // the for_each 0044bc00 builds each Property without RBXASSERT(isMemberOf) (as MachineConfiguration2008.cpp 0044bff0)
#include <algorithm>
#include <G3D/format.h>
#include "v8datamodel/GlobalSettings.h"
#include "util/Log.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"

// The property for_each increments inline (add 4 after the checked-iterator compare, as 0044bff0): unit-local inline
// specialization, the HistoryItemState.cpp pattern.
template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

namespace
{
	void logProperty(RBX::Reflection::ConstProperty property)
	{
		if (property.getDescriptor().hasStringValue())
		{
			RBX::Log::current()->writeEntry(RBX::Log::Information,
				G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.c_str(), property.getDescriptor().name.c_str(),
					property.getStringValue().c_str()).c_str());
		}
	}

	void logChild(boost::shared_ptr<RBX::Instance> instance)
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information, G3D::format("\t%s", instance->getName().c_str()).c_str());
		std::for_each(instance->properties_begin(), instance->properties_end(), logProperty);
	}
}

void nativeLogGlobalSettings()
{
	RBX::Log::current()->writeEntry(RBX::Log::Information, G3D::format("GlobalSettings ---------------------------------------").c_str());
	RBX::GlobalSettings::singleton()->visitChildren(logChild);
	RBX::Log::current()->writeEntry(RBX::Log::Information, G3D::format("End GlobalSettings -----------------------------------").c_str());
}

// INFERRED: the disassembly pushes four stack args and the caller cleans up
// (add esp,0x10) without loading ecx for the call, so fn_005a09d0 is declared
// __cdecl here rather than the __fastcall form suggested in the task.
extern "C" int __cdecl fn_005a09d0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b7c8 (probably a vtable); the target stores its address.
extern "C" char g_0094b7c8[];

// INFERRED: this target's own name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_005a1220(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a09d0(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094b7c8;
}
