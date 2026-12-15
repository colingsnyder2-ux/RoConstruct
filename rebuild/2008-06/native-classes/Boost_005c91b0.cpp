// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005c91b0: boost::detail::shared_count(ProfilingItem*, Creatable<Instance>::Deleter) and
#include "stats/Stats.h"
#include "util/Profiling.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
extern const char sProfilingItem[];
class ProfilingItem : public RBX::DescribedNonCreatable<ProfilingItem, RBX::Stats::Item, sProfilingItem>
{
	const RBX::Profiling::Profiler& profiler; // +0x158
public:
	ProfilingItem(const RBX::Profiling::Profiler& p) : profiler(p) {}
};
template boost::detail::shared_count::shared_count(ProfilingItem*, RBX::Creatable<RBX::Instance>::Deleter);

// 005a2ef0 (function0<int> from StatsWorldView bind) moved to Stopgap4_005a2ef0.cpp: needs the real StatsWorldView pmf size (8, two Notifier bases)
