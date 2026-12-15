// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/boost-function-pod-vtable /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/libs/boost_1_35_0
// 0045f0a0 Creatable<Instance>::create<TypedStatsItem<int>, const int*> (rc.py check exact). Used for the stats createCount factory.
#include "stats/Stats.h"
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int> > RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, const int*>(const int*);
