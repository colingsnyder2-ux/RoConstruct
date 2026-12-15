// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005c9240 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Stats::TypedMemItem *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Stats::TypedMemItem *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from StatsService.cpp), no afx prelude.
#include "stats/Stats.h"
#include "util/Log.h"
#include "util/Profiling.h"
#include <G3D/format.h>
#include <stdarg.h>
#include <stdio.h>

template boost::detail::shared_count::shared_count<RBX::Stats::TypedMemItem *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Stats::TypedMemItem *,RBX::Creatable<RBX::Instance>::Deleter);
