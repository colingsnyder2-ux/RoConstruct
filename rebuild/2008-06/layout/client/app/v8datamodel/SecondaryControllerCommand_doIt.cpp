// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}

	void recordCameraHistory(const char*, const Instance*);

	void SecondaryControllerCommand::doIt(IDataState* state)
	{
		applyController(2);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}
}
