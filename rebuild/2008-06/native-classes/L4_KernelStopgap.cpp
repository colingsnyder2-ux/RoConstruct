// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP: server-exact mined unit copy (roc_espeon_kernelarraysb60d020aaa946c57)
#include "G3D/Array.h"
struct KernelData { G3D::Array<void*> bodies,points,connectors,connectors2ndPass,additional; KernelData(); };
KernelData::KernelData() {}
