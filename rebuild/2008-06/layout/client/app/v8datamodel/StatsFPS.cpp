// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Profiling.h"

namespace RBX
{
	// INFERRED: process-wide window, see DebugSettingsProfiler.cpp (0094f640)
	extern double profilerWindow;

	double statsFPS(Profiling::CodeProfiler* p)
	{
		return p->getData(profilerWindow).getActualFPS();
	}
}
