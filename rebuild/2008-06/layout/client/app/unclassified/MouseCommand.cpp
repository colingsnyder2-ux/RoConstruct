#include "v8datamodel/MouseCommand.h"

namespace RBX {
void MouseCommand::capture()
{
    capturedMouse = true;
}
}

#include "../../../../../../tools/rbxgs/Client/Rendering/g3d/include/G3D/Ray.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
RBX::Surface* MouseCommand::getSurface(const RBX::UIEvent& uiEvent, RBX::PartInstance*& part, int& surfaceId)
{
	part = getPart(uiEvent, 0);
	if (part) {
		G3D::Ray ray = getUnitMouseRay(uiEvent);
		RBX::Surface* surface = part->getSurface(ray, surfaceId);
		if (surface)
			return surface;
	}
	return 0;
}
}
