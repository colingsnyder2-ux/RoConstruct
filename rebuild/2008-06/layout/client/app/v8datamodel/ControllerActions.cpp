// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}

	void recordCameraHistory(const char*, const Instance*);

}
