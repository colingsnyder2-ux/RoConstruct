// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// 00594e00: out-of-line CharacterAdded(Instance*) (header inline, shared_from 00618a40; ICF with CharacterRemoving).
// /Ob0 + a never-called user keeps the inline ctor as its own COMDAT.
#include "Network/Player.h"
namespace RBX { namespace Network {
	void v3CharacterEventUser(Instance* i, CharacterAdded** a, CharacterRemoving** r)
	{
		*a = new CharacterAdded(i);
		*r = new CharacterRemoving(i);
	}
} }
