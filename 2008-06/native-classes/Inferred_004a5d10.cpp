// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_004a5d10 (placeholder name for 004a5d10; sibling of sub_004a5d40: returns the MemberDescriptor's name string by value;
// real reflection headers, name at desc+4 -> Name+4 std::string copy-ctor)
#include "reflection/object.h"
#include "reflection/member.h"
#include "reflection/descriptor.h"
#include "util/Name.h"

namespace RBX {

std::string __stdcall sub_004a5d10(const Reflection::MemberDescriptor* desc)
{
	return desc->name.toString();
}

}
