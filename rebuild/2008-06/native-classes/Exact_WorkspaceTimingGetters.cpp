// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// Ownerless investigation ownerless:005a0100.
// Real owner recovered from rebuild/2008-06/native-headers/v8datamodel/Workspace.h:
//   double unknown0x410, unknown0x418, unknown0x420;  (fields initialized in the
//   Workspace constructor at AppUnit5A0_2008Workspace.cpp:324).
// Binary cluster 005a00f0/005a0100/005a0110/005a0120 reads exactly those three
// doubles at +0x410/+0x418/+0x420; the mined unit label "RBX::SpecialShape" is a
// mis-attribution (SpecialShape's observed instance size is 0x18c, far smaller
// than these offsets).
// Method names are INFERRED placeholders (identity tier); only the body/offset
// layout is byte-proved here.
#include "v8datamodel/Workspace.h"

double RBX::Workspace::getUnknown0x410() const { return unknown0x410; }   // 005a00f0
double RBX::Workspace::getUnknown0x418() const { return unknown0x418; }   // 005a0100
double RBX::Workspace::getUnknown0x420() const { return unknown0x420; }   // 005a0110
double RBX::Workspace::getUnknownSum() const                              // 005a0120
{
	return unknown0x420 + unknown0x418 + unknown0x410;
}
