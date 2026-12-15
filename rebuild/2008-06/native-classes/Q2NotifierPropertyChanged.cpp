// native-flags: /O2 /Ob1 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// NOT BYTE-EXACT 143 (same size at /Ob1; only the order of the by-value event copy loads/stores at 0040a57a differs)
// 2008-06 native Notifier<Class, Event>::raise instances, second batch (inactive); companion of NotifierRaiseTemplates2008.cpp.
// The bodies are the read-only util/Events.h templates (listener loop with RaiseRange; try/catch of std::exception in the
// listener overload). Event copies are inline, so the shared headers' declared-only copy constructors are defined here.
//   Notifier<Instance, PropertyChanged>::raise(event, listener) 0040a1c0 (197) and raise(event) 0040a530 (143)
//   Notifier<PartInstance, CanAggregateChanged>::raise(event) 0059b220 (122)
//   Notifier<Selection, SelectionChanged>::raise(event, listener) 00566960 (171)
//   (Notifier<FillToolColor, BrickColor>::raise(event, listener) 004305f0 moved to FillToolColorRaise.cpp)
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ToolsPart.h"

namespace RBX
{
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other) : property(other.property) {}
	// reflection/property.h declares Property(const Property&) without a body; the original copies the event's two
	// dwords inline at 0040a1dd (same unit-local definition as AppUnit460_2008MarshaledEventData.cpp).

	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged) const throw();
	// Notifier<FillToolColor, BrickColor>::raise(event, listener) 004305f0 moved to FillToolColorRaise.cpp (std-noinline-string).
}
