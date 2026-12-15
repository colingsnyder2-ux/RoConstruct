// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// hand-written 004f1ff0 RBX::ViewNew::LevelBuilder::offset (header-inline static in ViewNew/QuadVolume.h; address taken to force the out-of-line copy)
// PARKED: exact 100.00 but header-inline static needs an address-taking probe symbol (extra COMDAT/non-COMDAT def fails thr5); best 100 w/ probe
#include "ViewNew/QuadVolume.h"


struct Probe : RBX::ViewNew::LevelBuilder
{
	static float (* volatile ref)(RBX::ViewNew::RenderSurfaceType);
};

float (* volatile Probe::ref)(RBX::ViewNew::RenderSurfaceType) = &RBX::ViewNew::LevelBuilder::offset;
