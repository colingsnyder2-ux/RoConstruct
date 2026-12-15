// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/boost-noinline-shared-destructor
// 2008-06 subchat_2 recoveries (inactive). 00457b60: ServiceProvider::find<Stats::StatsService>() const. Same template
// body as AppUnit454_2008ReportStats.cpp, built with the out-of-line shared_ptr<Instance> destructor (00600660) the
// original calls, as the find<C>() rows of AppUnit450ServiceFind.cpp are.
#include "AppUnit454_2008ReportStats.cpp"
