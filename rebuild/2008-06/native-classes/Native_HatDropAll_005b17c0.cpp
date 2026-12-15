// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005b17c0: Hat::dropAll(ModelInstance*) = Accoutrement::dropAllOthers(character, 0) (server-exact src/2008-06/005b17c0.cpp
// forwards arg and 0 to 005b15e0). Caller 00575890 passes findLocalCharacter (0049aca0) result.
#include "v8datamodel/Accoutrement.h"

namespace RBX {
void Hat::dropAll(ModelInstance* character)
{
	Accoutrement::dropAllOthers(character, 0);
}
}
