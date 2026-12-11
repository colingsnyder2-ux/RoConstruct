// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004a5940 G3D::isFinite(double) as its own unit (hand-written: inline in g3dmath.h, emitted out-of-line in the original via CameraControl address use)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.
#include <G3D/g3dmath.h>

static bool (*keep)(double) = &G3D::isFinite;
