// L1 queue batch (inactive). 005a0e30 is Workspace::idle (global-namespace name in the registry): `world->update()`
// tail call (World::update 005e9520). Free __fastcall stand-in with the same ABI as the thiscall member; the owner
// adds the alias. INFERRED: the name idle and the forward to World::update (callee 005e9520 is update per World2008.h).
#include "v8datamodel/Workspace.h"
#include "v8world/World2008.h"
namespace RBX
{
	void __fastcall Workspace_idle_005a0e30(Workspace* self)
	{
		self->getWorld()->update();
	}
}
