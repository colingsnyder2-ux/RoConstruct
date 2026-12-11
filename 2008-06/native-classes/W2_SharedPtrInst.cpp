// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W2: boost::shared_ptr<Instance>::shared_ptr<TypedStatsItem<int>>(const shared_ptr<TypedStatsItem<int>>&) 004116f0, explicit instantiation.
#include "stats/Stats.h"
template boost::shared_ptr<RBX::Instance>::shared_ptr(const boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >&);
