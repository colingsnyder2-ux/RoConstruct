// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<float>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<float>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<float>, boost::function0<float, std::allocator<boost::function_base> >>(boost::function0<float, std::allocator<boost::function_base> >);

// 005a4cb0: explicit instantiation of the class the body at 005a4cb0 stores the vftable of (RTTI identity)
template class RBX::Stats::TypedStatsItem<int>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> >>(boost::function0<int, std::allocator<boost::function_base> >);

template class RBX::Stats::TypedStatsItem<double>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<double>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<double>, boost::function0<double, std::allocator<boost::function_base> >>(boost::function0<double, std::allocator<boost::function_base> >);
