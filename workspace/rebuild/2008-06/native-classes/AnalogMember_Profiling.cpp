// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
// dla 2026-12-13 (inactive): Source of the Profiling.obj member of pre5962_pre5872_analog_nodz.lib: only RBX::Profiling::init, the one row the link takes from it (Bucket/Profiler ctors and Mark::markTlsIndex come from the placed cand/ldr Profiling.obj). Body as Profiling.cpp line "void init(bool enabled)".
#include "util/Profiling.h"

namespace RBX { namespace Profiling {
void init(bool enabled) { if (enabled) Mark::markTlsIndex = TlsAlloc(); }
} }
