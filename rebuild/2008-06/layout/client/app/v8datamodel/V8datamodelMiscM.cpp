// 005e1690: explicit instantiation of the class the body at 005e1690 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Vector3.h>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Lighting2008.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,class G3D::Vector3 __cdecl(void),0>;

// 005e1780: explicit instantiation of the class the body at 005e1780 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,double __cdecl(void),0>;

// 00432520 ??$create@VAccoutrement@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VAccoutrement@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Accoutrement.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Accoutrement> RBX::Creatable<RBX::Instance>::create<RBX::Accoutrement>();

// INFERRED: RBX::ToolMouseCommand::sub_0064df30 (placeholder name for 0064df30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/ToolMouseCommand.h"
#include "v8datamodel/Tool.h"

RBX::MouseCommand* RBX::ToolMouseCommand::sub_0064df30(const UIEvent& uiEvent)
{
    updateTargetPoint(uiEvent);
    tool->deactivate();
    return ScriptMouseCommand::onMouseUp(uiEvent);
}

// 005c3370 ?create@Creator@?$FactoryProduct@VSparkles@RBX@@VInstance@2@$1?sSparkles@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@b: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Sparkles.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Sparkles, RBX::Instance, RBX::sSparkles>::Creator::create() const;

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
	// reflection/property.h declares Property(const Property&) without a body; the original copies the event's two
	// dwords inline at 0040a1dd (same unit-local definition as AppUnit460_2008MarshaledEventData.cpp).
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other) : property(other.property) {}
	inline CanAggregateChanged::CanAggregateChanged(const CanAggregateChanged& other) : canClump(other.canClump) {}

	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged, Listener<Instance, PropertyChanged>*) const;
	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged) const throw();
	template void Notifier<PartInstance, CanAggregateChanged>::raise(CanAggregateChanged) const throw();
	template void Notifier<Selection, SelectionChanged>::raise(SelectionChanged, Listener<Selection, SelectionChanged>*) const;
	// Notifier<FillToolColor, BrickColor>::raise(event, listener) 004305f0 moved to FillToolColorRaise.cpp (std-noinline-string).
}

// 0059d390: explicit instantiation of the class the body at 0059d390 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*, RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const, void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*, RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const, void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*, RBX::PartInstance::FormFactor (RBX::PartInstance::*)(), void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(char const*, char const*, RBX::PartInstance::FormFactor (RBX::PartInstance::*)(), void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&), RBX::Reflection::PropertyDescriptor::Functionality);
