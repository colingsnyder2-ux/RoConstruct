// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 007f3280 Team prop_Color ("TeamColor") dynamic initializer as its own unit (hand-written; body from Team.cpp)
#include "v8datamodel/Team.h"
namespace RBX
{
	static Reflection::PropDescriptor<Team, BrickColor> prop_Color("TeamColor", "Data", &Team::getTeamColor, &Team::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
}
