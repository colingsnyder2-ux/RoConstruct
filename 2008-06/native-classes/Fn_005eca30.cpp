// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// hand-written 005eca30 RBX::Surfaces::getSurfaceType (body from AppUnit5ECSurfaces.cpp; the per-face descriptors are that unit's file-local statics, declared extern here)
// PARKED: exact only with extern desc_ stand-ins for the unit-local Surfaces descriptor statics -> unresolved at link (playsolo116). Needs the whole Surfaces unit.
// roc-sym: ?getSurfaceType@Surfaces@RBX@@QBEABVPropertyDescriptor@Reflection@2@W4NormalId@2@@Z
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"

namespace RBX
{
	// INFERRED: stand-ins for the unit-local descriptor objects (only their addresses are used)
	extern char desc_RightType[], desc_BackType[], desc_LeftType[], desc_BottomType[], desc_FrontType[], desc_TopType[];

	const Reflection::PropertyDescriptor& Surfaces::getSurfaceType(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return *(const Reflection::PropertyDescriptor*)desc_RightType;
		case NORM_Z:
			return *(const Reflection::PropertyDescriptor*)desc_BackType;
		case NORM_X_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_LeftType;
		case NORM_Y_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_BottomType;
		case NORM_Z_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_FrontType;
		default:
		case NORM_Y:
			return *(const Reflection::PropertyDescriptor*)desc_TopType;
		}
	}
}
