// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5 STOPGAP probe: scalar deleting dtor 005b15c0 (Accoutrement). The vtable (so ??_G) only appears in a TU that defines a ctor;
// the inline COMDAT ctor below is a stand-in (never called), NOT the real ctor.
#include "v8datamodel/Accoutrement.h"
inline RBX::Accoutrement::Accoutrement() {}
void w5_f2(void* p) { ::new (p) RBX::Accoutrement; }
