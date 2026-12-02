// =============================================================================
// FaceInstance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FaceInstance.cpp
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

#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
char sFaceInstance[] = "FaceInstance";
FaceInstance::FaceInstance() : face(NORM_Z_NEG) {}
bool FaceInstance::askSetParent(const Instance* instance) const {
    return dynamic_cast<const PartInstance*>(instance) != NULL;
}
}

// 2008-06 native RBX::FaceInstance rows of the FaceInstance.cpp unit 005ef400..005ef79f (inactive), application range
// 005e8000..005f4000, against the committed native v8datamodel/FaceInstance.h (read-only). The constructor is defined
// only so this unit emits the FaceInstance vtables, ??_G and its ??_E adjustor thunks; the constructor row 005ef530 and
// ~FaceInstance 00597500 are counted by work/2008-06/shared-layouts/face-instance-lifetime.json (FaceInstanceLifetime.cpp),
// not here. setFace: face +0x140 (constructor store `mov [esi+0x140], 5`), then raisePropertyChanged(prop_Face 0097b57c).
// Verified by tests/record_native_app_unit5e8_2008.py.
#include "AppDraw/DrawAdorn.h"
#include <G3D/Color4.h>

namespace RBX
{
	const Reflection::EnumPropDescriptor<FaceInstance, NormalId> FaceInstance::prop_Face("Face", "Data", &FaceInstance::getFace, &FaceInstance::setFace, Reflection::PropertyDescriptor::STANDARD);   // 0097b57c (init 007f7600)


	// 005ef400 (108 bytes, ret 8; IRenderable subobject +0x130, so getParent() is [this-0x2c] and face [this+0x10]):
	// __RTDynamicCast Instance (0092907c) -> PartInstance (0092dd50), then G3D::Color3::orange 005149b0 widened to a
	// Color4 with alpha 1 (fld1), PartInstance::getPart 0059aa90 and DrawAdorn::partSurface 00677630(part, face,
	// adorn, color). selectState is unused.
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
