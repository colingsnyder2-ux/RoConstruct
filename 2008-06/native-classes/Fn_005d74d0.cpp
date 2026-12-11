// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 005d74d0 Humanoid::getWalkDirection as its own unit (hand-written: inline in Humanoid2008.h, emitted out-of-line via the propWalkDirection descriptor)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.
#include "humanoid/Humanoid2008.h"

static G3D::Vector3 (RBX::Humanoid::* keep)() const = &RBX::Humanoid::getWalkDirection;
