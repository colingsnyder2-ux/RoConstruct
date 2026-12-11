// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// hand-written 005ecb50 RBX::Surfaces::getParamB (body from AppUnit5ECSurfaces.cpp; the per-face descriptors are that unit's file-local statics, declared extern here)
// PARKED: exact only with extern desc_ stand-ins for the unit-local Surfaces descriptor statics -> unresolved at link (playsolo116). Needs the whole Surfaces unit.
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"

namespace RBX
{
	// INFERRED: stand-ins for the unit-local descriptor objects (only their addresses are used)
	extern char desc_RightParamB[], desc_BackParamB[], desc_LeftParamB[], desc_BottomParamB[], desc_FrontParamB[], desc_TopParamB[];

	const Reflection::PropertyDescriptor& Surfaces::getParamB(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return *(const Reflection::PropertyDescriptor*)desc_RightParamB;
		case NORM_Z:
			return *(const Reflection::PropertyDescriptor*)desc_BackParamB;
		case NORM_X_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_LeftParamB;
		case NORM_Y_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_BottomParamB;
		case NORM_Z_NEG:
			return *(const Reflection::PropertyDescriptor*)desc_FrontParamB;
		default:
		case NORM_Y:
			return *(const Reflection::PropertyDescriptor*)desc_TopParamB;
		}
	}
}
