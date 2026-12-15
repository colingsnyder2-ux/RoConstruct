// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 004a59e0 G3D::Vector3::isFinite as its own unit (hand-written: inline in Vector3.inl, emitted out-of-line in the original via ConvexPolyhedron.cpp)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.
#include <G3D/g3dmath.h>
#pragma auto_inline(off)
#include <G3D/Vector3.h>

static bool (G3D::Vector3::* keep)() const = &G3D::Vector3::isFinite;
