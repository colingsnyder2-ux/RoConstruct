// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 004ac430 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Stats::Item *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Stats::Item *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from StatsItemMethods2.cpp), no afx prelude.
#include "v8datamodel/Stats.h"
#include "util/Name.h"

template boost::detail::shared_count::shared_count<RBX::Stats::Item *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Stats::Item *,RBX::Creatable<RBX::Instance>::Deleter);
