// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "util/Object.h"

namespace RBX
{
	ScriptMouseCommand::ScriptMouseCommand(Workspace* workspace)
		: MouseCommand(workspace)
	{
		mouse = Creatable<Instance>::create<Mouse>();
		mouse->setCommand(this);
	}
}
