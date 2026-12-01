// 005654a0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// INFERRED: RBX::Reflection::TypedPropertyDescriptor::sub_00564290 (placeholder name for 00564290 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/property.h"

template<>
void RBX::Reflection::TypedPropertyDescriptor<double>::sub_00564290(DescribedBase* instance, const Value& value) const
{
	double converted = value.get<double>();
	getset->setValue(instance, converted);
}

// 0056e200: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"

namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<double>::convertToString(getValue(instance));
}

}
}

// 0056e240: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Property.h"

namespace RBX {
namespace Reflection {

template<>
bool TypedPropertyDescriptor<double>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	double value;
	if (StringConverter<double>::convertToValue(text, value))
	{
		setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// 005656b0: explicit instantiation of the class the body at 005656b0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "v8datamodel/DebugSettings.h"
#include "v8world/World2008.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::World::EThrottle>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::World::EThrottle>::EnumPropDescriptor(char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::World::EThrottle), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::World::EThrottle>::EnumPropDescriptor(char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::World::EThrottle const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::World::EThrottle>::EnumPropDescriptor(char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::World::EThrottle), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::World::EThrottle>::EnumPropDescriptor(char const*, char const*, RBX::World::EThrottle (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::World::EThrottle const&), RBX::Reflection::PropertyDescriptor::Functionality);

#include "v8datamodel/ClickDetector.h"
#include "Network/Players.h"

// INFERRED: unknown globals (property descriptor desc_FrontendMouseClick and signal descriptor event_MouseClick)
extern "C" char g_0097bf64[];
extern "C" char g_0097bf80[];

extern "C" void __fastcall fn_00629ac0(RBX::ClickDetector* self, int unusedEdx, RBX::PartInstance* part, float distance)
{
    float& maxActivationDistance = *reinterpret_cast<float*>(reinterpret_cast<char*>(self) + 0x144);
    bool& frontendMouseClick = *reinterpret_cast<bool*>(reinterpret_cast<char*>(self) + 0x148);
    if (distance < maxActivationDistance) {
        frontendMouseClick = !frontendMouseClick;
        self->raisePropertyChanged(
            *reinterpret_cast<const RBX::Reflection::PropertyDescriptor*>(g_0097bf64));
        if (RBX::Network::Players::backendProcessing(self, true)) {
            reinterpret_cast<RBX::Reflection::SignalDesc<RBX::ClickDetector, void(void)>*>(g_0097bf80)->fire(self);
        }
    }
}
