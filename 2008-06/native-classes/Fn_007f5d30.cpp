// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /fp:fast /U_RELEASEASSERT /I{headers}-parent
// hand-written 007f5d30 Camera desc_CoordFrame ("CoordinateFrame") dynamic initializer as its own unit (hand-written; descriptor from Camera.cpp)
// roc-sym: ??__Edesc_CoordFrame@RBX@@YAXXZ
// PARKED: exact 100.00 (static desc) but extract_fn: no canonical definer for ??__Edesc_CoordFrame@RBX (non-static variant fails thr5: extra data def)
#include "v8datamodel/Camera.h"
namespace RBX
{
	static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_CoordFrame("CoordinateFrame", "Data", &Camera::getCameraCoordinateFrame, &Camera::setCameraCoordinateFrameNoLerp, Reflection::PropertyDescriptor::STREAMING);
}
