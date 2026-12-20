// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/variants/boost-function-pod-vtable /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/libs/boost_1_35_0
// 0045f020 Creatable<Instance>::create<TypedStatsItem<double>, const double*> (rc.py check exact; ICF: code is type-independent). Used for the stats createTime factory.
#include "stats/Stats.h"
template boost::shared_ptr<RBX::Stats::TypedStatsItem<double> > RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<double>, const double*>(const double*);
