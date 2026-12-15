// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 004d7180 ?invalidateLighting@ViewRbxGfx@ViewNew@RBX@@EAEX_N@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "RenderLib/ViewNew2008.h"
void RBX::ViewNew::ViewRbxGfx::invalidateLighting(bool all)
{ lightingValid = false; if (all) skyValid = false; }
