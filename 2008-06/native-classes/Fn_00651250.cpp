// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00651250 public: class boost::shared_ptr<class RBX::Instance> const & __thiscall std::vector<class boost::shared_ptr<class RBX::Instance>,class std::allocator<class boost::shared_ptr<class RBX::Instance> > >::at(unsigned int)const  as its own unit (template mode, extract_fn.py; includes from FamA_VectorUfill_00412140.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"

template boost::shared_ptr<RBX::Instance> const & std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >::at(unsigned int)const;
