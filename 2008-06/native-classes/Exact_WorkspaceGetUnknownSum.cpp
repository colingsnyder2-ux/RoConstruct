// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// Ownerless investigation ownerless:005a0120.
// Real owner recovered from rebuild/2008-06/native-headers/v8datamodel/Workspace.h:
//   double unknown0x410, unknown0x418, unknown0x420;   (INFERRED names; read at +0x410/+0x418/+0x420)
//   double getUnknownSum() const;                      // 005a0120 -> unknown0x420 + unknown0x418 + unknown0x410
// Binary target 005a0120 (19 B):
//   fld qword ptr [ecx + 0x420]   // load unknown0x420
//   fadd qword ptr [ecx + 0x418]   // add unknown0x418
//   fadd qword ptr [ecx + 0x410]   // add unknown0x410
//   ret                            // return sum on x87 stack
// The mined unit label "RBX::SpecialShape" is a mis-attribution: SpecialShape's observed instance
// size is 0x18c, far smaller than offset 0x420. These three doubles belong to RBX::Workspace.
// Method names are INFERRED placeholders (identity tier); only the body/offset layout is proved here.
#include "v8datamodel/Workspace.h"

double RBX::Workspace::getUnknownSum() const                          // 005a0120
{
	return unknown0x420 + unknown0x418 + unknown0x410;
}
