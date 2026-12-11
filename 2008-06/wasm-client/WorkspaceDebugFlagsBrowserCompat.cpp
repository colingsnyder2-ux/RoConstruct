// Browser-only narrow RBX::Workspace debug flags.
//
// Recovered ClassStaticsPart2008.cpp / DebugSettings*.cpp define
// Workspace::showWorldCoord / showHashGrid (= false) but those units pull in
// extra undefined symbols; only these two statics are provided here. Browser
// default matches recovered (false).
#include "v8datamodel/Workspace.h"

namespace RBX
{
	bool Workspace::showWorldCoord = false;
	bool Workspace::showHashGrid = false;
}
