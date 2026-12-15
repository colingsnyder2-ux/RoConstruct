// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// 005a02e0 RBX::statsFPS: FPS of the profiler over the process-wide profilerWindow (.data 0094f640, initial 3.0).
#include "util/Profiling.h"

namespace RBX {
// INFERRED: process-wide window, see DebugSettingsProfiler.cpp (0094f640)
extern double profilerWindow;
double statsFPS(Profiling::CodeProfiler* p)
{
	return p->getData(profilerWindow).getActualFPS();
}
}
