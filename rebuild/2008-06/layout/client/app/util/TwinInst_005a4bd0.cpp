// 005a4bd0: explicit instantiation of the class the body at 005a4bd0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<float>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<float>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<float>, boost::function0<float, std::allocator<boost::function_base> >>(boost::function0<float, std::allocator<boost::function_base> >);

// 005a4cb0: explicit instantiation of the class the body at 005a4cb0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Stats::TypedStatsItem<int>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> >>(boost::function0<int, std::allocator<boost::function_base> >);
