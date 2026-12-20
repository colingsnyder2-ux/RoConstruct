// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /I{headers}/variants/boost-function-pod-vtable /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/libs/boost_1_35_0
// 005bc860 public: __thiscall RBX::Stats::TypedStatsItem<unsigned int>::TypedStatsItem<unsigned int>(unsigned int const *) as its own unit (template mode, extract_fn.py; includes from TwinInst_005bc860.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "stats/Stats.h"

template RBX::Stats::TypedStatsItem<unsigned int>::TypedStatsItem<unsigned int>(unsigned int const *);
