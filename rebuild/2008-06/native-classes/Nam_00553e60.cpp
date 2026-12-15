// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src /I{headers}
// 2008-06 RBX::Name::NamMap::~NamMap 00553e60. Scratch header _scratch_nam/util/Name.h: NamMap is a nested class deriving std::map (core header has a typedef + TODO).
#include "util/Name.h"

namespace RBX
{
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}
