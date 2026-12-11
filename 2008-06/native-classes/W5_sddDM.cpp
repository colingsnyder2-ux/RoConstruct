// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5 STOPGAP probe: scalar deleting dtor 0057bbe0 (DataModel). ??_G only appears in a TU that defines a ctor; the inline COMDAT ctor
// below is a stand-in (never called), NOT the real ctor 0057b9f0.
#include "v8datamodel/DataModel.h"
inline RBX::DataModel::DataModel() : VerbContainer(NULL) {}
void w5_f1(void* p) { ::new (p) RBX::DataModel; }
