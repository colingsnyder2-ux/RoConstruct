// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Player.h"

namespace RBX
{
	namespace Network
	{
		void v3CharacterEventUser(Instance* i, CharacterAdded** a, CharacterRemoving** r)
		{
			*a = new CharacterAdded(i);
			*r = new CharacterRemoving(i);
		}
	}
}
