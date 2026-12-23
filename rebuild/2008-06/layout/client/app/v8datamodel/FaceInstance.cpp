// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/PartInstance.h"
#include "AppDraw/DrawAdorn.h"
#include <G3D/Color4.h>

namespace RBX {
const char sFaceInstance[] = "FaceInstance";
FaceInstance::FaceInstance() : face(NORM_Z_NEG) {}
bool FaceInstance::askSetParent(const Instance* instance) const {
    return dynamic_cast<const PartInstance*>(instance) != NULL;
}
}

namespace RBX
{
	const Reflection::EnumPropDescriptor<FaceInstance, NormalId> FaceInstance::prop_Face("Face", "Data", &FaceInstance::getFace, &FaceInstance::setFace, Reflection::PropertyDescriptor::STANDARD);   // 0097b57c (init 007f7600)

	// 005ef400
	void FaceInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(getParent()))
		{
			DrawAdorn::partSurface(part->getPart(), face, adorn, G3D::Color4(G3D::Color3::orange()));
		}
	}

	void FaceInstance::setFace(NormalId value)
	{
		if (face != value)
		{
			face = value;
			raisePropertyChanged(prop_Face);
		}
	}
}
