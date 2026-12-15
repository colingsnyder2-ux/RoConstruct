// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP Z1: tiny accessors, unit-local names (owner adds aliases to the real classes).
#include <windows.h>
struct V3Z1 { float x, y, z; };
struct LtZ1_004d6f80 { char pad[0x270]; V3Z1 top; V3Z1 getTop() const; };  // INFERRED: Color3 at +0x270 per asm
V3Z1 LtZ1_004d6f80::getTop() const { V3Z1 r; r.x = top.x; r.y = top.y; r.z = top.z; return r; }
struct CamZ1_005cc000 { char pad[0x1d8]; int mode; void alwaysMode(); };    // INFERRED: int field +0x1d8 per asm
void CamZ1_005cc000::alwaysMode() { mode = 0; }
struct RectZ1_006f7a90 : RECT { RectZ1_006f7a90(); };
RectZ1_006f7a90::RectZ1_006f7a90() { ::SetRectEmpty(this); }
