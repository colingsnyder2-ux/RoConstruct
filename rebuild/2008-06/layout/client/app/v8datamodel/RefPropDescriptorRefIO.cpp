// =============================================================================
// RefPropDescriptorRefIO.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/RefPropDescriptorRefIO.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: setValue(InstanceHandle) is the 004915e0 callee (allocates a handle copy, sets type 8).
// INFERRED: the empty inline ~Local_RefIO_Handle makes the handle non-trivial, which reproduces the original's callee-destroyed
#include "v8datamodel/MergeBinder2008.h"
#include "v8tree/Instance.h"
#include "util/Name.h"
#include "v8xml/XmlElement.h"

namespace RBX
{
	// INFERRED: 00491760 builds the InstanceHandle through the out-of-line ctor 00594e00 (thiscall, one stack arg) directly
	struct Local_RefIO_Handle
	{
		void* ptr;
		void* count;
		Local_RefIO_Handle(Instance*);
		Local_RefIO_Handle(const Local_RefIO_Handle&);   // never defined: elided
		~Local_RefIO_Handle() {}
	};
	struct Local_RefIO_NameValue { void setValue(Local_RefIO_Handle); };   // XmlNameValuePair::setValue(InstanceHandle) 004915e0 (thiscall)
	// INFERRED: 00491760 adds 0x10 (no null test) to reach XmlNameValuePair inside XmlElement before the member call.
	struct Local_RefIO_Pad { char pad[0x10]; };
	struct Local_RefIO_Element : Local_RefIO_Pad, Local_RefIO_NameValue {};
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			reinterpret_cast<Local_RefIO_Element*>(element)->setValue(Local_RefIO_Handle(getset->getValue(instance)));
		}

		template void RefPropDescriptor<Instance, Instance>::writeValue(const DescribedBase*, XmlElement*) const;

	}
}

#pragma comment(linker, "/alternatename:??0Local_RefIO_Handle@RBX@@QAE@PAVInstance@1@@Z=_fn_00594e00")
#pragma comment(linker, "/alternatename:?setValue@Local_RefIO_NameValue@RBX@@QAEXULocal_RefIO_Handle@2@@Z=_fn_004915e0")
