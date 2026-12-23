// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
	struct Local_RefIO_NameValue { void setValue(Local_RefIO_Handle); };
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
