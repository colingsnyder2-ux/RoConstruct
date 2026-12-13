// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 00445b60 hand-written: std::vector<RBX::Reflection::PropertyDescriptor*>::_Tidy instantiation (template mode).
#include <vector>
#include "reflection/property.h"

template void std::vector<RBX::Reflection::PropertyDescriptor*>::_Tidy();
