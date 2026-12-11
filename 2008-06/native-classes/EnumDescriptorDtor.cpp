// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native Reflection::EnumDescriptor::~EnumDescriptor 0056c080 (donor tools/openrbx reflection_property.cpp:72 for the
// body; the allItems vector and Type base destruction are inline in the target).
#include "reflection/enumconverter.h"
#include <algorithm>

namespace RBX { namespace Reflection {
EnumDescriptor::~EnumDescriptor()
{
    allEnums().erase(std::find(allEnums().begin(), allEnums().end(), this));
}
}}
