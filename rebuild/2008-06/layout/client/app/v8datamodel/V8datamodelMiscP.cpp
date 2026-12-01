#include "v8datamodel/Lighting2008.h"
#include "util/RunStateOwner.h"

extern "C" char g_0097a99c[];
extern "C" int fn_004651c0(int a1);

namespace RBX {

// INFERRED: the stored field is colorShiftBottom, despite the function name.
void Lighting::setAmbientBottom(G3D::Color3 value)
{
	if (value != colorShiftBottom)
	{
		colorShiftBottom = value;
		raisePropertyChanged(*reinterpret_cast<const Reflection::PropertyDescriptor*>(g_0097a99c));
		fireLightingChanged(false);
		RunService* runService = reinterpret_cast<RunService*>(fn_004651c0(reinterpret_cast<int>(this)));
		if (runService)
			runService->invalidateRunViews();
	}
}

}

#include "v8datamodel/Sky.h"

// INFERRED: Instructions match with relocations masked; relocation targets remain unverified.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);

// INFERRED: sub_004d6fb0 (placeholder name for 004d6fb0 from the identity tier): returns the translation of the camera focus frame; body byte-proved
#include "v8datamodel/Camera.h"

namespace RBX {
G3D::Vector3 Camera::sub_004d6fb0() const
{
	return G3D::Vector3(cameraFocus.translation.x, cameraFocus.translation.y, cameraFocus.translation.z);
}
}

// 005e1560: explicit instantiation of the class the body at 005e1560 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,float __cdecl(void),0>;

// 005e1690: explicit instantiation of the class the body at 005e1690 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Vector3.h>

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
