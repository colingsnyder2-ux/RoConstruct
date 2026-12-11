// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
// 005a8260 initLocalScope hand-written unit (R3 manual, body from Guid.cpp); localScope is the 00976b64 global defined by the Guid unit.
#include "util/Guid.h"
#include <string>
extern const RBX::Name* localScope;
void initLocalScope()
{
    std::string guid;
    RBX::Guid::generateGUID(guid);
    localScope = &RBX::Name::declare(guid.c_str(), -1);
}
