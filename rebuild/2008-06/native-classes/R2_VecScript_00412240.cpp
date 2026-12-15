// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// R2: std::vector<boost::shared_ptr<RBX::Script>>::_Insert_n 00412240 (explicit instantiation).
#include <vector>
#include "script/Script.h"
template class std::vector<boost::shared_ptr<RBX::Script> >;
