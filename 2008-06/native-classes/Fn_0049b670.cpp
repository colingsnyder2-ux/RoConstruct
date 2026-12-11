// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 0049b670 public: virtual class boost::any::placeholder * __thiscall boost::any::holder<class boost::shared_ptr<class RBX::Instance> >::clone(void)const  as its own unit (template mode, extract_fn.py; includes from BoundFuncDescRecovery_00559cb0.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"

template boost::any::placeholder * boost::any::holder<boost::shared_ptr<RBX::Instance> >::clone(void)const;
