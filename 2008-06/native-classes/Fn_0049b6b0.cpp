// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 0049b6b0 public: class boost::any & __thiscall boost::any::operator=<class boost::shared_ptr<class RBX::Instance> >(class boost::shared_ptr<class RBX::Instance> const &) as its own unit (template mode, extract_fn.py; includes from BoundFuncDescRecovery_00559cb0.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"

template boost::any & boost::any::operator=<boost::shared_ptr<RBX::Instance> >(boost::shared_ptr<RBX::Instance> const &);
