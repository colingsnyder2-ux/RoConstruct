// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "v8datamodel/Value.h"

RBX::ObjectValue::ObjectValue()
{
    std::string name("Value");
    Instance::setName(name);
}
