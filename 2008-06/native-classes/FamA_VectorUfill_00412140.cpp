// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 std::vector<boost::shared_ptr<RBX::Instance>>::_Ufill 00412140 (inactive); library COMDAT, emitted by resize().
#include "v8tree/Instance.h"
#include <vector>
template class std::vector<boost::shared_ptr<RBX::Instance> >;
