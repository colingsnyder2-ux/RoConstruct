// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 RBX::ScriptContext::write: ScriptContext vtable 008347f0 slot 14 (Instance::write slot; Instance has 00558c50)
// is 00416690 `xor eax, eax / ret`, the ICF-folded body it shares with Visit::write: a ScriptContext writes no XML element.
#include "script/ScriptContext.h"

namespace RBX
{
	XmlElement* ScriptContext::write()
	{
		return NULL;
	}
}
